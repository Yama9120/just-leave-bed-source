// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GuideSubsystem.generated.h"

class AGuidePin;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGuideChanged, const FText&, Message);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetChanged, AActor*, Target);

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UGuideSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void ShowGuide(const FText& Message, const TArray<TObjectPtr<AGuidePin>>& Pins);
	void ReachPin(const AGuidePin* Pin);

	UPROPERTY(BlueprintAssignable)
	FOnGuideChanged OnGuideChanged;
	UPROPERTY(BlueprintAssignable)
	FOnTargetChanged OnTargetChanged;

private:
	void NotifyTarget();

	UPROPERTY()
	TArray<TWeakObjectPtr<AGuidePin>> CurrentPins;
	int32 PinIndex = 0;
	TWeakObjectPtr<AGuidePin> TargetPin;
};
