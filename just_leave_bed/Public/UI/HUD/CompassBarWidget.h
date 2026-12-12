// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CompassBarWidget.generated.h"

class AActor;
class UImage;
class UMaterialInstanceDynamic;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UCompassBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetTarget(AActor* NewTarget);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	void UpdateTargetMarker(float CameraYaw);
	void ShowOnlyMarker(UImage* Marker);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> StripImage;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> TargetMarker;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> OffLeftMarker;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> OffRightMarker;
	UPROPERTY(EditDefaultsOnly, Category = "Compass")
	float HalfAngle = 50.0f;
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> StripMaterial;

	TWeakObjectPtr<AActor> Target;
};
