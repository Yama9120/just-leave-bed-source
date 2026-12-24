// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Menu/PauseWidget.h"
#include "UI/Menu/ControlTypeButton.h"
#include "Components/PanelWidget.h"
#include "Components/Image.h"
#include "System/RunTracker.h"

void UPauseWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 開いたときは最初のボタンの操作説明を表示する（入力に合わせる処理は次のコミットで追加）
	if (!ControlTypeButtons.IsEmpty())
	{
		SelectControlType(ControlTypeButtons[0]);
	}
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
