// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CompassBarWidget.generated.h"

class UImage;
class UMaterialInstanceDynamic;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UCompassBarWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> StripImage;
	UPROPERTY(EditDefaultsOnly, Category = "Compass")
	float HalfAngle = 50.0f;
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> StripMaterial;
};
