// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/GuideTrigger.h"
#include "System/GuideSubsystem.h"

void AGuideTrigger::OnPlayerEnter(APlayerCharacter* Player)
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

	// プレイヤーがトリガーに入ったときにガイド文言を表示する
	GuideSubsystem->ShowGuide(GuideMessage);
}
