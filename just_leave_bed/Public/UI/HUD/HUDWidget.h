// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameMode/GamePhase.h"
#include "HUDWidget.generated.h"

class AActor;
class UTextBlock;
class UWidgetAnimation;
class UStageProgressWidget;
class UCompassBarWidget;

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
	void BindGameMode();
	void HandlePhaseChanged(EGamePhase NewPhase);

	void BindLives();
	UFUNCTION()
	void HandleLivesChanged(int32 NewLives);

	void HandleGameCleared();

	void BindProgress();
	UFUNCTION()
	void HandleCheckpointReached();

	void BindGuide();
	UFUNCTION()
	void HandleGuideChanged(const FText& Message);
	UFUNCTION()
	void HandleTargetChanged(AActor* Target);

	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> FadeInAnim;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LifeCountText;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UStageProgressWidget> StageProgress;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GuideText;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCompassBarWidget> CompassBar;
};
