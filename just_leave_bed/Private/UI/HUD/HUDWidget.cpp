// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/HUDWidget.h"
#include "GameMode/PlayerGameMode.h"

void UHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BindPhase();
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
