// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Menu/BaseWidget.h"
#include "Components/Button.h"
#include "UI/Menu/MenuButton.h"
#include "Controllers/MyPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Framework/Application/SlateApplication.h"

void UBaseWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// ボタン以外の場所のクリックも受け取れるように、Widget 自体を Hit Test 対象にする
	SetVisibility(ESlateVisibility::Visible);

	if (ButtonPlay)
	{
		ButtonPlay->OnClicked.AddUniqueDynamic(this, &UBaseWidget::OnButtonPlayClicked);
	}
	if (ButtonQuit)
	{
		ButtonQuit->OnClicked.AddUniqueDynamic(this, &UBaseWidget::OnButtonQuitClicked);
	}
	if (ButtonReStart)
	{
		ButtonReStart->OnClicked.AddUniqueDynamic(this, &UBaseWidget::OnButtonReStartClicked);
	}

	SetInitialFocus();
}

void UBaseWidget::OnButtonPlayClicked(UMenuButton* Button)
{
	AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetOwningPlayer());
	if (PlayerController)
	{
		PlayerController->CloseMenuWidget();
	}
}

void UBaseWidget::OnButtonQuitClicked(UMenuButton* Button)
{
	// PlayerControllerを取得してゲームを終了する
	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		UKismetSystemLibrary::QuitGame(GetWorld(), PlayerController, EQuitPreference::Quit, false);
	}
}

void UBaseWidget::OnButtonReStartClicked(UMenuButton* Button)
{
	// ゲームのポーズを解除する（止めていたゲームの再開）
	UGameplayStatics::SetGamePaused(GetWorld(), false);

	// 現在のレベル名を取得（今回は一つのレベルで行うので、現在のレベルが分かれば良い）
	FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(GetWorld());

	// 現在のレベルを再読み込みする
	UGameplayStatics::OpenLevel(GetWorld(), FName(*CurrentLevelName));
}

void UBaseWidget::SetInitialFocus()
{
	if (ButtonPlay)
	{
		ButtonPlay->FocusInnerButton();
	}
}

FReply UBaseWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);

	// ボタン外のクリックではフォーカスを動かさないよう、今のフォーカス先をそのまま返す
	TSharedPtr<SWidget> FocusedWidget = FSlateApplication::Get().GetUserFocusedWidget(InMouseEvent.GetUserIndex());
	if (FocusedWidget.IsValid())
	{
		return FReply::Handled().SetUserFocus(FocusedWidget.ToSharedRef(), EFocusCause::SetDirectly);
	}
	else
	{
		return FReply::Handled();
	}
}
