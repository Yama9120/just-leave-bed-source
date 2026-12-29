// Fill out your copyright notice in the Description page of Project Settings.

#include "Gimmicks/LaunchPoint.h"
#include "Gimmicks/MovingObject.h"
#include "Components/ArrowComponent.h"
#include "TimerManager.h"

ALaunchPoint::ALaunchPoint()
{
	PrimaryActorTick.bCanEverTick = false;

	Muzzle = CreateDefaultSubobject<UArrowComponent>(TEXT("Muzzle"));
	SetRootComponent(Muzzle);
}

void ALaunchPoint::Fire()
{
	UWorld* const World = GetWorld();

	if (World == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("World is null in ALaunchPoint::Fire()"));
		return;
	}
	if (ObjectClass == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("ObjectClass is null in ALaunchPoint::Fire() for LaunchPoint: %s"), *GetName());
		return;
	}

	FActorSpawnParameters ActorSpawnParams;

	// 重なっていてもスポーンするように設定
	ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// スポーンするアクターを生成する
	AMovingObject* SpawnedObject = World->SpawnActor<AMovingObject>(ObjectClass, GetActorLocation(), GetActorRotation(), ActorSpawnParams);
	if (SpawnedObject)
	{
		// 止めるときに消せるように、出した物体を覚えておく（寿命切れなどで自分から消えることもあるので弱参照）
		SpawnedObjects.Add(SpawnedObject);

		// 発射した物体が消えたときに通知を受け取るようにする
		SpawnedObject->OnDestroyed.AddDynamic(this, &ALaunchPoint::HandleObjectDestroyed);

		// 発射した物体の数をカウントする
		LaunchedCount++;
	}
}

void ALaunchPoint::Launch()
{
	// 発射中フラグを立てる
	LaunchedCount = 0;
	bLaunching = true;

	// 投げ始めは、物体を出す時刻より WindupTime 秒だけ前にする
	float WaitTime = FMath::Max(0.0f, Delay - WindupTime);

	if (Delay < WindupTime)
	{
		UE_LOG(LogTemp, Warning, TEXT("LaunchPoint %s: Delay is shorter than WindupTime. The first launch is delayed to WindupTime."), *GetName());
	}
	if (Interval > 0.0f && Interval < WindupTime)
	{
		UE_LOG(LogTemp, Warning, TEXT("LaunchPoint %s: Interval is shorter than WindupTime. Some launches will be skipped."), *GetName());
	}

	if (Interval <= 0.0f && WaitTime <= 0.0f)
	{
		// 間隔も遅延もない場合は即座に発射
		StartThrow();
	}
	else if (Interval <= 0.0f && WaitTime > 0.0f)
	{
		// 待ち時間のみの場合は、待ち時間後に一度だけ投げ始める
		GetWorldTimerManager().SetTimer(Timer, this, &ALaunchPoint::StartThrow, WaitTime, false);
	}
	else if (Interval > 0.0f)
	{
		// 間隔がある場合は、待ち時間後から間隔ごとに投げ始める（回数は OnTimer で数える）
		FireCount = 0;
		GetWorldTimerManager().SetTimer(Timer, this, &ALaunchPoint::OnTimer, Interval, true, WaitTime);
	}
}

void ALaunchPoint::StopLaunch()
{
	// 遅れ・間隔の発射と、投げ始めのあとの発射予定を止める
	GetWorldTimerManager().ClearTimer(Timer);
	GetWorldTimerManager().ClearTimer(FireTimer);

	// 発射中フラグを下ろす
	bLaunching = false;

	// 出した物体を消す（Destroyでは失敗の通知は出ない。寿命切れはLifeSpanExpiredで拾っているため）
	for (const TWeakObjectPtr<AMovingObject>& Object : SpawnedObjects)
	{
		// すでに寿命で消えた物体は無効になっているので、残っているものだけ消す
		if (Object.IsValid())
		{
			Object->Destroy();
		}
	}

	// 配列を初期化する
	SpawnedObjects.Empty();
}

void ALaunchPoint::OnTimer()
{
	StartThrow();
	FireCount++;

	if (Count > 0 && FireCount >= Count)
	{
		GetWorldTimerManager().ClearTimer(Timer);
	}
}

void ALaunchPoint::StartThrow()
{
	// 投げる人がアニメーションを始められるように、物体を出す前に通知する
	OnThrowStarted.Broadcast();

	if (WindupTime <= 0.0f)
	{
		// 手を離すまでの時間がなければ、すぐに物体を出す
		Fire();
	}
	else
	{
		// 手を離す時刻に物体を出す
		GetWorldTimerManager().SetTimer(FireTimer, this, &ALaunchPoint::Fire, WindupTime, false);
	}
}

void ALaunchPoint::HandleObjectDestroyed(AActor* DestroyedActor)
{
	if (!bLaunching)
	{
		return;
	}

	// 発射した物体が消えたので、配列から削除する
	// OnDestroyed は消える途中で呼ばれ、まだ有効と判定されるため、先に配列から外す
	SpawnedObjects.Remove(Cast<AMovingObject>(DestroyedActor));

	CheckFinished();
}

void ALaunchPoint::CheckFinished()
{
	// 発射間隔がない時は一回のみの発射なので、発射予定の数を１にする
	int32 PlannedCount = 1;
	if (Interval > 0.0f)
	{
		PlannedCount = Count;
	}

	// 発射予定の数が0以下の場合は、打ち続けるため発射終了通知を送らない
	if (PlannedCount <= 0)
	{
		return;
	}

	// 発射した数が予定の数に達していない場合は、発射終了通知を送らない
	if (LaunchedCount < PlannedCount)
	{
		return;
	}

	// 発射した物体がまだ残っている場合は、発射終了通知を送らない
	for (const TWeakObjectPtr<AMovingObject>& Object : SpawnedObjects)
	{
		if (Object.IsValid())
		{
			return;
		}
	}

	// 二重に通知しないよう、発射中フラグを下ろす（この後に物が消えても HandleObjectDestroyed で無視される）
	bLaunching = false;
	UE_LOG(LogTemp, Log, TEXT("LaunchPoint %s finished launching."), *GetName());
	// 発射終了通知を送る
	OnLaunchFinished.Broadcast();
}
