// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/PlayerTrigger.h"
#include "GuidePin.generated.h"

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API AGuidePin : public APlayerTrigger
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, Category = "Guide")
	void OnTargetStateChanged(bool bIsTarget);

protected:
	virtual void OnPlayerEnter(APlayerCharacter* Player) override;
	virtual void OnTargetStateChanged_Implementation(bool bIsTarget);
};
