// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Menu/MenuButton.h"
#include "CommonInputTypeEnum.h"
#include "ControlTypeButton.generated.h"

class UTexture2D;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UControlTypeButton : public UMenuButton
{
	GENERATED_BODY()

public:
	UTexture2D* GetGuideTexture() const;
	ECommonInputType GetInputType() const;
	void SetCurrent(bool bCurrent);

protected:
	virtual void ApplyStyle(bool bSelected) override;

	UPROPERTY(EditAnywhere, Category = "Guide")
	ECommonInputType InputType;
	UPROPERTY(EditAnywhere, Category = "Guide")
	TObjectPtr<UTexture2D> GuideTexture;
	UPROPERTY(EditAnywhere, Category = "Style")
	FLinearColor CurrentColor;
	UPROPERTY(EditAnywhere, Category = "Style")
	FLinearColor CurrentTextColor;

private:
	bool bIsCurrent = false;
};
