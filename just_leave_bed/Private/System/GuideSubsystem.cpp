// Fill out your copyright notice in the Description page of Project Settings.

#include "System/GuideSubsystem.h"

void UGuideSubsystem::ShowGuide(const FText& Message, const UObject* Source)
{
	// 文言を出したトリガーを記憶
	CurrentSource = Source;

	// 文言の変化を通知
	OnGuideChanged.Broadcast(Message);
}

void UGuideSubsystem::HideGuide(const UObject* Source)
{
	// 文言を出したトリガーと同じトリガーからの通知でなければ無視する
	if (CurrentSource != Source)
	{
		return;
	}

	CurrentSource = nullptr;

	// 文言を消したことを通知
	OnGuideChanged.Broadcast(FText::GetEmpty());
}
