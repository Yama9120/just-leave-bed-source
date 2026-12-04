// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Menu/MenuButton.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "UI/Menu/MenuButtonStyle.h"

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

	if (!Style)
	{
		UE_LOG(LogTemp, Warning, TEXT("MenuButton: Style is not set. Button colors are not applied."));
	}
}

void UMenuButton::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	// マウスが乗ったボタンにフォーカスを移し、選択表示をフォーカス側に一本化する
	FocusInnerButton();
}

void UMenuButton::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);

	// フォーカスが当たったら選択状態の見た目にする
	ApplyStyle(true);
}

void UMenuButton::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);

	// フォーカスが外れたら通常状態の見た目に戻す
	ApplyStyle(false);
}

void UMenuButton::NativePreConstruct()
{
	Super::NativePreConstruct();

	// ボタンに表示する文字を反映する
	if (LabelText)
	{
		LabelText->SetText(ButtonLabel);
	}

	// スタイルが設定されていれば、背景のブラシをスタイルのものに置き換える
	if (Style && Background)
	{
		Background->UBorder::SetBrush(Style->BackgroundBrush);
	}

	if (IsDesignTime())
	{
		// デザイン時はプレビュー用の選択状態を反映する
		ApplyStyle(bPreviewSelected);
	}
	else
	{
		// 実行時はフォーカス状態に応じて見た目を変えるので、初期状態は通常状態にする
		ApplyStyle(false);
	}
}

void UMenuButton::HandleInnerClicked()
{
	OnClicked.Broadcast(this);
}

void UMenuButton::ApplyStyle(bool bSelected)
{
	if (!Style && !Background && !LabelText)
	{
		return;
	}

	if (bSelected)
	{
		Background->SetBrushColor(Style->SelectedColor);
		LabelText->SetColorAndOpacity(Style->SelectedTextColor);
	}
	else
	{
		Background->SetBrushColor(Style->NormalColor);
		LabelText->SetColorAndOpacity(Style->NormalTextColor);
	}
}
