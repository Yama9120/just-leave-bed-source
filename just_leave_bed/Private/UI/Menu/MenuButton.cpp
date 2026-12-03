// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Menu/MenuButton.h"
#include "Components/Button.h"

void UMenuButton::FocusInnerButton()
{
	if (InnerButton)
	{
		InnerButton->SetKeyboardFocus();
	}
}

void UMenuButton::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (InnerButton)
	{
		InnerButton->OnClicked.AddDynamic(this, &UMenuButton::HandleInnerClicked);
	}
}

void UMenuButton::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	// マウスが乗ったボタンにフォーカスを移し、選択表示をフォーカス側に一本化する
	FocusInnerButton();
}

void UMenuButton::HandleInnerClicked()
{
	OnClicked.Broadcast(this);
}
