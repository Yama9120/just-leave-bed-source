// Fill out your copyright notice in the Description page of Project Settings.

#include "System/GuideSubsystem.h"
#include "Items/GuidePin.h"

void UGuideSubsystem::ShowGuide(const FText& Message, const TArray<TObjectPtr<AGuidePin>>& Pins)
{
	// 文言の変化を通知
	OnGuideChanged.Broadcast(Message);

	// ピンを新しい指示のものに置き換え、最初のピンから案内する
	CurrentPins.Empty();
	for (AGuidePin* Pin : Pins)
	{
		if (Pin)
		{
			CurrentPins.Add(Pin);
		}
	}
	PinIndex = 0;

	NotifyTarget();
}

void UGuideSubsystem::NotifyTarget()
{
	AActor* Target = nullptr;

	// 今のピンを目的地として通知する（ピンがない、またはアンロードされて消えていれば nullptr）
	if (CurrentPins.IsValidIndex(PinIndex))
	{
		Target = CurrentPins[PinIndex].Get();
	}

	UE_LOG(LogTemp, Log, TEXT("GuideSubsystem: Target changed to %s."), Target ? *Target->GetName() : TEXT("None"));

	OnTargetChanged.Broadcast(Target);
}
