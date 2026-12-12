// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/HUDWidget.h"
#include "UI/HUD/StageProgressWidget.h"
#include "UI/HUD/CompassBarWidget.h"
#include "GameMode/PlayerGameMode.h"
#include "System/RetrySubsystem.h"
#include "System/GuideSubsystem.h"
#include "Components/TextBlock.h"
#include "Animation/WidgetAnimation.h"

void UHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BindGameMode();
	BindLives();
	BindProgress();
	BindGuide();
}

void UHUDWidget::BindGameMode()
{
	APlayerGameMode* GameMode = GetWorld()->GetAuthGameMode<APlayerGameMode>();
	if (!GameMode)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidget: PlayerGameMode not found. HUD will not follow the phase or game clear."));
		return;
	}

	// GameMode より先に生成された場合に備えて、現在のフェーズを先に反映する
	HandlePhaseChanged(GameMode->GetCurrentPhase());

	// フェーズ変更後に表示を切り替える
	GameMode->OnPhaseChanged.AddUObject(this, &UHUDWidget::HandlePhaseChanged);
	// クリアしたら HUD をフェードアウトする
	GameMode->OnGameCleared.AddUObject(this, &UHUDWidget::HandleGameCleared);
}

void UHUDWidget::HandlePhaseChanged(EGamePhase NewPhase)
{
	// 3D ゲームフェーズのときだけ フェードインしながら HUD を表示する（2D の表示は DreamGameWidget 側で行う）
	if (NewPhase == EGamePhase::EGP_3DGame)
	{
		SetVisibility(ESlateVisibility::HitTestInvisible);
		PlayAnimation(FadeInAnim);
	}
	// リザルトでは直前の表示を保つ（3D で失敗したときは HUD を残し、2D で失敗したときは非表示のまま）
	else if (NewPhase == EGamePhase::EGP_Result)
	{
		return;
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

void UHUDWidget::HandleGameCleared()
{
	// フェードインのアニメーションを逆再生して HUD を消す
	PlayAnimationReverse(FadeInAnim);
}

void UHUDWidget::BindProgress()
{
	APlayerGameMode* GameMode = GetWorld()->GetAuthGameMode<APlayerGameMode>();
	URetrySubsystem* RetrySubsystem = GetWorld()->GetSubsystem<URetrySubsystem>();
	if (!GameMode || !RetrySubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidget: PlayerGameMode or RetrySubsystem not found. Progress will not be shown."));
		return;
	}

	if (GameMode->GetCheckpointCount() <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidget: CheckpointCount is not set in GameMode. Progress will not be shown."));
		StageProgress->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	// スタートからゴールまでの進捗を表示するため、セクション数を設定する（ゴールも含めるため +1）
	StageProgress->SetupSections(GameMode->GetCheckpointCount() + 1);

	// 生成時点の進行度は補間せず、その位置に置く
	StageProgress->SetReached(RetrySubsystem->GetReachedCheckpoint(), true);

	// チェックポイントに到達したときに進行度を更新する
	RetrySubsystem->OnCheckpointReached.AddDynamic(this, &UHUDWidget::HandleCheckpointReached);
}

void UHUDWidget::HandleCheckpointReached()
{
	URetrySubsystem* RetrySubsystem = GetWorld()->GetSubsystem<URetrySubsystem>();
	if (RetrySubsystem)
	{
		// チェックポイントに到達したときに進行度を更新する
		StageProgress->SetReached(RetrySubsystem->GetReachedCheckpoint(), false);
	}
}

void UHUDWidget::BindGuide()
{
	UGuideSubsystem* GuideSubsystem = GetWorld()->GetSubsystem<UGuideSubsystem>();
	if (!GuideSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidget: GuideSubsystem not found. Guide message will not be shown."));
		return;
	}

	// 生成時点では範囲に入っていないので、文言は出さない（GuideText を非表示にする）
	HandleGuideChanged(FText::GetEmpty());
	// 最初は目的地を出さない（生成時点で指示が出ていることはないため）
	HandleTargetChanged(nullptr);

	// ガイド文言が変化したときに表示を更新する
	GuideSubsystem->OnGuideChanged.AddDynamic(this, &UHUDWidget::HandleGuideChanged);
	// 目的地が変わったら、コンパスバーに渡す
	GuideSubsystem->OnTargetChanged.AddDynamic(this, &UHUDWidget::HandleTargetChanged);
}

void UHUDWidget::HandleGuideChanged(const FText& Message)
{
	// 空の文言なら非表示にし、それ以外は文言を表示する
	if (Message.IsEmpty())
	{
		GuideText->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		GuideText->SetVisibility(ESlateVisibility::HitTestInvisible);
		GuideText->SetText(Message);
	}
}

void UHUDWidget::HandleTargetChanged(AActor* Target)
{
	// 目的地が変わったら、コンパスバーに渡す
	CompassBar->SetTarget(Target);
}
