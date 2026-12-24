// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Menu/BaseWidget.h"
#include "CommonInputTypeEnum.h"
#include "PauseWidget.generated.h"

class UImage;
class UPanelWidget;
class UControlTypeButton;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API UPauseWidget : public UBaseWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;
	virtual void OnButtonReStartClicked(UMenuButton* Button);
	UFUNCTION()
	void OnControlTypeClicked(UMenuButton* Button);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> ControlTypeBox;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> GuideImage;

private:
	void SelectControlType(UControlTypeButton* Target);
	void OnInputMethodChanged(ECommonInputType NewInputType);
	void SelectByInputType(ECommonInputType InputType);

	UPROPERTY(Transient)
	TArray<TObjectPtr<UControlTypeButton>> ControlTypeButtons;
};
