// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/GuideTrigger.h"
#include "Items/GuidePin.h"
#include "System/GuideSubsystem.h"
#include "Gimmicks/Gimmick.h"

void AGuideTrigger::BeginPlay()
{
	Super::BeginPlay();

	// ターゲットのギミックが設定されていなければ、範囲に入ったときに文言を出すので、ここでは何もしない
	if (!TargetGimmick)
	{
		return;
	}

	// ターゲットのギミックが完了したときに文言を出す
	TargetGimmick->OnCompleted.AddDynamic(this, &AGuideTrigger::HandleTargetCompleted);
}

void AGuideTrigger::OnPlayerEnter(APlayerCharacter* Player)
{
	// ターゲットのギミックが設定されているときは、範囲に入っても文言を出さない（ギミック完了時に出すため）
	if (TargetGimmick)
	{
		return;
	}

	ShowMessage();
}

void AGuideTrigger::HandleTargetCompleted()
{
	ShowMessage();
}

void AGuideTrigger::ShowMessage()
{
	// 一度文言を出したトリガーは反応しない
	if (bIsShown)
	{
		return;
	}

	UGuideSubsystem* GuideSubsystem = GetWorld()->GetSubsystem<UGuideSubsystem>();
	if (!GuideSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("GuideTrigger: GuideSubsystem not found. Guide message will not be shown."));
		return;
	}

	// 文言を出したことを記録する
	bIsShown = true;

	// このトリガーの文言とピンで、表示中の指示を置き換える
	GuideSubsystem->ShowGuide(GuideMessage, GuidePins);
}