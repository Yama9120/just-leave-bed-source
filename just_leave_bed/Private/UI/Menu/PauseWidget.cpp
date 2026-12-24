// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Menu/PauseWidget.h"
#include "UI/Menu/ControlTypeButton.h"
#include "Components/PanelWidget.h"
#include "Components/Image.h"
#include "System/RunTracker.h"
#include "CommonInputSubsystem.h"

void UPauseWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UCommonInputSubsystem* InputSubsystem = UCommonInputSubsystem::Get(GetOwningLocalPlayer());
	if (!InputSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("PauseWidget: CommonInputSubsystem is not found. Control guide does not follow input type."));
		// 入力に合わせられないので、最初のボタンを表示しておく
		if (!ControlTypeButtons.IsEmpty())
		{
			SelectControlType(ControlTypeButtons[0]);
		}
		return;
	}

	// 表示中だけ、入力の種類が変わったことを受け取る
	InputSubsystem->OnInputMethodChangedNative.AddUObject(this, &UPauseWidget::OnInputMethodChanged);

	// 開いたときは、今の入力に合う操作説明を表示する
	SelectByInputType(InputSubsystem->GetCurrentInputType());
}

void UPauseWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	// ControlTypeBox に置いた切り替えボタンを集め、押されたときの処理をつなぐ
	for (UWidget* Child : ControlTypeBox->GetAllChildren())
	{
		if (UControlTypeButton* ControlButton = Cast<UControlTypeButton>(Child))
		{
			ControlTypeButtons.Add(ControlButton);
			ControlButton->OnClicked.AddDynamic(this, &UPauseWidget::OnControlTypeClicked);
		}
	}

	if (ControlTypeButtons.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("PauseWidget: No ControlTypeButton in ControlTypeBox. Control guide is not shown."));
	}
}

void UPauseWidget::NativeDestruct()
{
	UCommonInputSubsystem* InputSubsystem = UCommonInputSubsystem::Get(GetOwningLocalPlayer());
	if (InputSubsystem)
	{
		// 閉じているあいだは受け取らない
		InputSubsystem->OnInputMethodChangedNative.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UPauseWidget::OnButtonReStartClicked(UMenuButton* Button)
{
	Super::OnButtonReStartClicked(Button);

	// リトライ回数を加算する（クリア時はリセット）
	if (URunTracker* Tracker = GetGameInstance()->GetSubsystem<URunTracker>())
	{
		Tracker->AddRetry();
	}
}

void UPauseWidget::OnControlTypeClicked(UMenuButton* Button)
{
	if (UControlTypeButton* ControlButton = Cast<UControlTypeButton>(Button))
	{
		SelectControlType(ControlButton);
	}
}

void UPauseWidget::SelectControlType(UControlTypeButton* Target)
{
	if (!Target)
	{
		return;
	}

	// 選んだボタンの操作説明を表示する
	if (UTexture2D* Texture = Target->GetGuideTexture())
	{
		GuideImage->SetBrushFromTexture(Texture);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PauseWidget: GuideTexture is not set on %s."), *Target->GetName());
	}

	// 選択中の色は選んだボタンだけにつける
	for (UControlTypeButton* ControlButton : ControlTypeButtons)
	{
		if (ControlButton == Target)
		{
			ControlButton->SetCurrent(true);
		}
		else
		{
			ControlButton->SetCurrent(false);
		}
	}
}

void UPauseWidget::OnInputMethodChanged(ECommonInputType NewInputType)
{
	SelectByInputType(NewInputType);
}

void UPauseWidget::SelectByInputType(ECommonInputType InputType)
{
	for (UControlTypeButton* ControlButton : ControlTypeButtons)
	{
		if (ControlButton->GetInputType() == InputType)
		{
			SelectControlType(ControlButton);
			return;
		}
	}

	// 合うボタンが無いときは今の表示のままにする
	UE_LOG(LogTemp, Warning, TEXT("PauseWidget: No ControlTypeButton for input type %s."), *UEnum::GetValueAsString(InputType));
}
