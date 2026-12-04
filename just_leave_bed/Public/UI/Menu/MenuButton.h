// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MenuButton.generated.h"

class UMenuButtonStyle;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UMenuButton : public UUserWidget
{
	GENERATED_BODY()

public:
	void FocusInnerButton();
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMenuButtonClicked, UMenuButton*, Button);
	FOnMenuButtonClicked OnClicked;

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual void NativePreConstruct() override;

	UPROPERTY(EditAnywhere, Category = "Style")
	TObjectPtr<UMenuButtonStyle> Style;
	UPROPERTY(EditAnywhere, Category = "Style")
	FText ButtonLabel;
	UPROPERTY(EditAnywhere, Category = "Style")
	bool bPreviewSelected = false;
	UPROPERTY(meta = (BindWidget))
	class UButton* InnerButton;
	UPROPERTY(meta = (BindWidget))
	class UBorder* Background;
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* LabelText;

	UFUNCTION()
	void HandleInnerClicked();

private:
	void ApplyStyle(bool bSelected);
};
