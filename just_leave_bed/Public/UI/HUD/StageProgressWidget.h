// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateBrush.h"
#include "StageProgressWidget.generated.h"

class UProgressBar;
class UHorizontalBox;
class UImage;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UStageProgressWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetupSections(int32 Count);
	void SetReached(int32 Reached, bool bInstant);

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> FillBar;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> SectionBox;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> PositionIcon;

	UPROPERTY(EditDefaultsOnly, Category = "Progress")
	FSlateBrush MarkerBrush;
	UPROPERTY(EditDefaultsOnly, Category = "Progress")
	float MoveSpeed = 4.0f;
	int32 SectionCount = 0;
	float TargetRatio = 0.0f;
	float DisplayRatio = 0.0f;
};
