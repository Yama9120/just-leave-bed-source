// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GamePhase.h"
#include "UI/Menu/MenuTypes.h"
#include "GameFramework/GameModeBase.h"
#include "PlayerGameMode.generated.h"

class UStartWidget;
class UResultWidget;
class UFailWidget;
class UDreamGameWidget;
class UInputMappingContext;
class AMyPlayerController;
class UEnhancedInputLocalPlayerSubsystem;
class ACineCameraActor;
class UCutsceneManager;
class ULevelSequence;

// フェーズが変わったときの通知
DECLARE_MULTICAST_DELEGATE_OneParam(FOnPhaseChanged, EGamePhase);
// ゲームクリア時の通知
DECLARE_MULTICAST_DELEGATE(FOnGameCleared);

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API APlayerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	void ShowResultWidget();
	void ShowFailWidget();
	void SetPhaseWidgetInteraction(bool bEnabled);
	void SkipCurrentCutscene();
	void SetPhase(EGamePhase NewPhase);
	EGamePhase GetCurrentPhase() const;
	FInputProfile GetInputProfileForPhase(EGamePhase Phase) const;
	bool CanPause() const;
	void EnterDreamGame();
	void StartIntroCutscene();
	void StartWakeCutscene();

	// レベル内のチェックポイントの総数を返す（進行度の表示に使う）
	int32 GetCheckpointCount() const { return CheckpointCount; }

	FOnPhaseChanged OnPhaseChanged;
	FOnGameCleared OnGameCleared;

protected:
	APlayerGameMode();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void SetupTitleCamera();

	UPROPERTY(EditDefaultsOnly, Category = "Phase")
	TMap<EGamePhase, FInputProfile> PhaseInputProfiles;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UDreamGameWidget> DreamGameWidgetClass;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UStartWidget> StartWidgetClass;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UResultWidget> ResultWidgetClass;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UFailWidget> FailWidgetClass;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> SkipGuideWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> ActiveSkipGuideWidget;

	UPROPERTY()
	TObjectPtr<ACineCameraActor> TitleCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cutscene")
	TObjectPtr<UCutsceneManager> CutsceneManager;

	UPROPERTY(EditDefaultsOnly, Category = "Cutscene")
	TObjectPtr<ULevelSequence> IntroCutscene;
	UPROPERTY(EditDefaultsOnly, Category = "Cutscene")
	TObjectPtr<ULevelSequence> WakeCutscene;
	UPROPERTY(EditDefaultsOnly, Category = "Cutscene")
	float WakeCameraBlendTime = 0.5f;

	// レベル内のチェックポイントの総数（BP で設定する。ゴールは含めない）
	UPROPERTY(EditDefaultsOnly, Category = "Progress")
	int32 CheckpointCount = 0;

private:
	void HandleDreamGameFinished(bool bSuccess);
	AMyPlayerController* GetMyPlayerController() const;

	UFUNCTION()
	void HandleIntroCutsceneFinished();
	UFUNCTION()
	void HandleWakeCutsceneFinished();

	void BindRetrySubsystem();
	UFUNCTION()
	void HandleGameOver();

	UPROPERTY()
	TObjectPtr<UDreamGameWidget> ActiveDreamGameWidget;

	EGamePhase CurrentPhase = EGamePhase::EGP_Title;
};
