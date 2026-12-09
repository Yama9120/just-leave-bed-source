// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GuideSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGuideChanged, const FText&, Message);

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UGuideSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void ShowGuide(const FText& Message, const UObject* Source);
	void HideGuide(const UObject* Source);

	UPROPERTY(BlueprintAssignable)
	FOnGuideChanged OnGuideChanged;

private:
	TWeakObjectPtr<const UObject> CurrentSource;
};
