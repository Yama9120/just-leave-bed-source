// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LaunchPoint.generated.h"

class AMovingObject;
class UArrowComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLaunchFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnThrowStarted);

UCLASS()
class JUST_LEAVE_BED_API ALaunchPoint : public AActor
{
	GENERATED_BODY()

public:
	ALaunchPoint();

	UFUNCTION(BlueprintCallable)
	void Fire();
	UFUNCTION(BlueprintCallable)
	void Launch();
	UFUNCTION(BlueprintCallable)
	void StopLaunch();

	FOnLaunchFinished OnLaunchFinished;

	// 物体を出す前の通知（投げる人がアニメーションを始めるため。物体を出す WindupTime 秒前に送る）
	UPROPERTY(BlueprintAssignable)
	FOnThrowStarted OnThrowStarted;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AMovingObject> ObjectClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UArrowComponent> Muzzle;

	// 発射までの遅延時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", Units = "s"))
	float Delay = 0.0f;
	// 発射間隔
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", Units = "s"))
	float Interval = 0.0f;
	// 発射回数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0", EditCondition = "Interval > 0"))
	int32 Count = 0;
	// 投げ始めから物を出すまでの秒数
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", Units = "s"))
	float WindupTime = 0.0f;

private:
	void OnTimer();
	void StartThrow();

	UFUNCTION()
	void HandleObjectDestroyed(AActor* DestroyedActor);
	void CheckFinished();

	TArray<TWeakObjectPtr<AMovingObject>> SpawnedObjects;

	FTimerHandle Timer;
	FTimerHandle FireTimer;
	int32 FireCount = 0;

	int32 LaunchedCount;
	bool bLaunching = false;
};
