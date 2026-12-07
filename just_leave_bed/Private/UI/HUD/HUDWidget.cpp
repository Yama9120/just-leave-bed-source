// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/HUDWidget.h"
#include "GameMode/PlayerGameMode.h"
#include "System/RetrySubsystem.h"
#include "Components/TextBlock.h"

void UHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BindPhase();
	BindLives();
}

void UHUDWidget::BindPhase()
{
	APlayerGameMode* GameMode = GetWorld()->GetAuthGameMode<APlayerGameMode>();
	if (!GameMode)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidget: PlayerGameMode not found. HUD visibility will not follow the phase."));
		return;
	}

	// GameMode より先に生成された場合に備えて、現在のフェーズを先に反映する
	HandlePhaseChanged(GameMode->GetCurrentPhase());

	// フェーズ変更後に表示を切り替える
	GameMode->OnPhaseChanged.AddUObject(this, &UHUDWidget::HandlePhaseChanged);
}

void UHUDWidget::HandlePhaseChanged(EGamePhase NewPhase)
{
	// 3D ゲームフェーズのときだけ HUD を表示する（2D の表示は DreamGameWidget 側で行う）
	if (NewPhase == EGamePhase::EGP_3DGame)
	{
		SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	else
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UHUDWidget::BindLives()
{
	URetrySubsystem* RetrySubsystem = GetWorld()->GetSubsystem<URetrySubsystem>();
	if (!RetrySubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidget: RetrySubsystem not found. Lives will not be shown."));
		return;
	}

	// 生成時点でのライフ数を反映する
	HandleLivesChanged(RetrySubsystem->GetLives());

	// ライフ数が変化したときに表示を更新する
	RetrySubsystem->OnLivesChanged.AddDynamic(this, &UHUDWidget::HandleLivesChanged);
}

void UHUDWidget::HandleLivesChanged(int32 NewLives)
{
	// 残りのライフ数を表示する
	LifeCountText->SetText(FText::AsNumber(NewLives));
}
