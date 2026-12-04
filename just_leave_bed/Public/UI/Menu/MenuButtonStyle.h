// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MenuButtonStyle.generated.h"

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UMenuButtonStyle : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FLinearColor NormalColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FLinearColor SelectedColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FLinearColor NormalTextColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FLinearColor SelectedTextColor;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FSlateBrush BackgroundBrush;
};
