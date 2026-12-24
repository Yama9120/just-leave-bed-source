// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Menu/ControlTypeButton.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"

UTexture2D* UControlTypeButton::GetGuideTexture() const
{
	return GuideTexture;
}

ECommonInputType UControlTypeButton::GetInputType() const
{
	return InputType;
}

void UControlTypeButton::SetCurrent(bool bCurrent)
{
	bIsCurrent = bCurrent;

	// フォーカス中ならフォーカスの見た目を保ち、そうでなければ選択中か通常の見た目にする
	ApplyStyle(IsHovered() || HasKeyboardFocus());
}

void UControlTypeButton::ApplyStyle(bool bSelected)
{
	if (bSelected == false && bIsCurrent == true)
	{
		if (!Background || !LabelText)
		{
			return;
		}

		// フォーカスはないが選択中なので、選択中の色にする
		Background->SetBrushColor(CurrentColor);
		LabelText->SetColorAndOpacity(CurrentTextColor);
	}
	else
	{
		// フォーカス中、または選択中でないときは、親の見た目（フォーカス／通常）に任せる
		Super::ApplyStyle(bSelected);
	}
}
