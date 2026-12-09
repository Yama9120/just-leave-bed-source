// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/GuideTrigger.h"
#include "System/GuideSubsystem.h"

void AGuideTrigger::OnPlayerEnter(APlayerCharacter* Player)
{
	UGuideSubsystem* GuideSubsystem = GetWorld()->GetSubsystem<UGuideSubsystem>();
	if (!GuideSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("GuideTrigger: GuideSubsystem not found. Guide message will not be shown."));
		return;
	}

	// プレイヤーがトリガーに入ったときにガイド文言を表示する
	GuideSubsystem->ShowGuide(GuideMessage, this);
}

void AGuideTrigger::OnPlayerExit(APlayerCharacter* Player)
{
	UGuideSubsystem* GuideSubsystem = GetWorld()->GetSubsystem<UGuideSubsystem>();
	if (!GuideSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("GuideTrigger: GuideSubsystem not found. Guide message will not be hidden."));
		return;
	}

	// プレイヤーがトリガーから出たときにガイド文言を消す
	GuideSubsystem->HideGuide(this);
}
