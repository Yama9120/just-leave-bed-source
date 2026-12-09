// Fill out your copyright notice in the Description page of Project Settings.

#include "System/GuideSubsystem.h"

void UGuideSubsystem::ShowGuide(const FText& Message)
{
	// 文言の変化を通知
	OnGuideChanged.Broadcast(Message);
}
