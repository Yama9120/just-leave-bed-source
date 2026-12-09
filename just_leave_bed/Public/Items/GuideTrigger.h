// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/PlayerTrigger.h"
#include "GuideTrigger.generated.h"

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API AGuideTrigger : public APlayerTrigger
{
	GENERATED_BODY()

protected:
	virtual void OnPlayerEnter(APlayerCharacter* Player) override;
	virtual void OnPlayerExit(APlayerCharacter* Player) override;

	UPROPERTY(EditInstanceOnly, Category = "Guide", meta = (MultiLine = true))
	FText GuideMessage;
};
