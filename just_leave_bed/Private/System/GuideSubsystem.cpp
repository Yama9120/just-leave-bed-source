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

void UGuideSubsystem::ReachPin(const AGuidePin* Pin)
{
	// 現在の指示のピンの中で、到達したピンが何番目かを探す
	const int32 ReachedIndex = CurrentPins.IndexOfByKey(Pin);

	// 今の指示に含まれないピン、またはすでに通り過ぎたピンなら何もしない（後戻りで案内を戻さないため）
	if (ReachedIndex == INDEX_NONE || ReachedIndex < PinIndex)
	{
		return;
	}

	// 着いたピンの次へ進める（途中のピンを飛ばして先のピンに着いた場合も、その次から案内する）
	PinIndex = ReachedIndex + 1;
	NotifyTarget();
}

void UGuideSubsystem::NotifyTarget()
{
	AGuidePin* NewPin = nullptr;

	// 今のピンを目的地として通知する（ピンがない、またはアンロードされて消えていれば nullptr）
	if (CurrentPins.IsValidIndex(PinIndex))
	{
		NewPin = CurrentPins[PinIndex].Get();
	}

	// 目的地が変わったら、前のピンには外れたことを、新しいピンには目的地になったことを伝える（見た目の表示は BP 側で行う）
	if (NewPin != TargetPin.Get())
	{
		if (TargetPin.IsValid())
		{
			TargetPin->OnTargetStateChanged(false);
		}
		if (NewPin)
		{
			NewPin->OnTargetStateChanged(true);
		}
		TargetPin = NewPin;
	}

	UE_LOG(LogTemp, Log, TEXT("GuideSubsystem: Target changed to %s."), NewPin ? *NewPin->GetName() : TEXT("None"));

	OnTargetChanged.Broadcast(NewPin);
}
