// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameMode/GamePhase.h"
#include "HUDWidget.generated.h"

class UTextBlock;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

private:
	void BindPhase();
	void HandlePhaseChanged(EGamePhase NewPhase);
	void BindLives();
	UFUNCTION()
	void HandleLivesChanged(int32 NewLives);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LifeCountText;
};
