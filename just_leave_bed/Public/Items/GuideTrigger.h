// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/PlayerTrigger.h"
#include "GuideTrigger.generated.h"

class AGimmick;
class AGuidePin;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API AGuideTrigger : public APlayerTrigger
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void OnPlayerEnter(APlayerCharacter* Player) override;

	UPROPERTY(EditInstanceOnly, Category = "Guide", meta = (MultiLine = true))
	FText GuideMessage;
	UPROPERTY(EditInstanceOnly, Category = "Guide")
	TObjectPtr<AGimmick> TargetGimmick;
	UPROPERTY(EditInstanceOnly, Category = "Guide")
	TArray<TObjectPtr<AGuidePin>> GuidePins;

private:
	UFUNCTION()
	void HandleTargetCompleted();
	void ShowMessage();

	bool bIsShown = false;
};
