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

protected:
	virtual void OnPlayerEnter(APlayerCharacter* Player) override;
};
