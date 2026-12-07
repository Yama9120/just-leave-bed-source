// Fill out your copyright notice in the Description page of Project Settings.

#include "GameMode/PlayerGameMode.h"
#include "UI/Menu/StartWidget.h"
#include "UI/Menu/ResultWidget.h"
#include "UI/Menu/FailWidget.h"
#include "UI/DreamGame/DreamGameWidget.h"
#include "Blueprint/UserWidget.h"
#include "Controllers/MyPlayerController.h"
#include "Characters/PlayerCharacter.h"
#include "CineCameraActor.h"
#include "EngineUtils.h"
#include "Cutscene/CutsceneManager.h"
#include "System/RunTracker.h"
#include "System/RetrySubsystem.h"

APlayerGameMode::APlayerGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	CutsceneManager = CreateDefaultSubobject<UCutsceneManager>(TEXT("CutsceneManager"));
}

void APlayerGameMode::BeginPlay()
{
	Super::BeginPlay();

	SetupTitleCamera();

	if (StartWidgetClass)
	{
		AMyPlayerController* PlayerController = GetMyPlayerController();
		if (PlayerController)
		{
			PlayerController->OpenMenuWidget(StartWidgetClass);
		}
	}

	if (IntroCutscene)
	{
		CutsceneManager->OnCutsceneFinished.AddDynamic(this, &APlayerGameMode::HandleIntroCutsceneFinished);
	}
	if (WakeCutscene)
	{
		CutsceneManager->OnCutsceneFinished.AddDynamic(this, &APlayerGameMode::HandleWakeCutsceneFinished);
	}

	// RetrySubsystemのバインドを行う
	BindRetrySubsystem();
}

void APlayerGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// ゲームフェーズが2Dゲームまたは3Dゲームの場合、RunTrackerにゲーム時間を追加する
	if (CurrentPhase == EGamePhase::EGP_2DGame || CurrentPhase == EGamePhase::EGP_3DGame)
	{
		if (URunTracker* Tracker = GetGameInstance()->GetSubsystem<URunTracker>())
		{
			Tracker->AddGameTime(DeltaSeconds);
		}
	}
}

void APlayerGameMode::SetupTitleCamera()
{
	// レベル内のすべての CineCameraActor を検索し、"TitleCamera" タグを持つものを見つける
	for (TActorIterator<ACineCameraActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(TEXT("TitleCamera")))
		{
			TitleCamera = *It;
			break;
		}
	}

	if (!TitleCamera)
	{
		UE_LOG(LogTemp, Warning, TEXT("BeginPlay: TitleCamera not found in level."));
	}
	else
	{
		// タイトルカメラに切り替える処理を次のティックに遅延させる
		GetWorldTimerManager().SetTimerForNextTick([this]() {
			if (AMyPlayerController* PC = GetMyPlayerController())
			{
				// タイトルカメラに切り替える
				PC->SetViewTarget(TitleCamera);
			}
		});
	}
}

FInputProfile APlayerGameMode::GetInputProfileForPhase(EGamePhase Phase) const
{
	// Phaseに対応する入力プロファイルを取得する
	if (const FInputProfile* Found = PhaseInputProfiles.Find(Phase)) // Find関数は、指定されたキーに対応する値へのポインタを返す
	{
		return *Found;
	}

	// もし見つからなかった場合はデフォルトの入力プロファイルを返す
	UE_LOG(LogTemp, Warning, TEXT("Input profile for phase %s not found."), *UEnum::GetValueAsString(Phase));
	return FInputProfile();
}

void APlayerGameMode::SetPhase(EGamePhase NewPhase)
{
	if (CurrentPhase == NewPhase)
	{
		return;
	}

	CurrentPhase = NewPhase;

	// Debug用
	UE_LOG(LogTemp, Log, TEXT("%s"), *UEnum::GetValueAsString(CurrentPhase));

	// 変更後のフェーズに応じた入力プロファイルを適用する
	AMyPlayerController* PlayerController = GetMyPlayerController();
	if (PlayerController)
	{
		PlayerController->RefreshInputProfile();

		APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(PlayerController->GetPawn());
		if (PlayerCharacter)
		{
			// 操作キャラの移動・当たり判定などは3Dゲームフェーズのときだけ有効にする
			if (CurrentPhase == EGamePhase::EGP_3DGame)
			{
				PlayerCharacter->SetGameplayActive(true);
			}
			else
			{
				PlayerCharacter->SetGameplayActive(false);
			}
		}
	}

	// フェーズの変更を通知する
	OnPhaseChanged.Broadcast(CurrentPhase);
}

EGamePhase APlayerGameMode::GetCurrentPhase() const
{
	return CurrentPhase;
}

bool APlayerGameMode::CanPause() const
{
	return CurrentPhase != EGamePhase::EGP_Result;
}

void APlayerGameMode::EnterDreamGame()
{
	// 現在のフェーズが2Dイントロムービーでない場合は何もしない
	if (CurrentPhase != EGamePhase::EGP_2DIntroMovie)
	{
		return;
	}

	if (!DreamGameWidgetClass)
	{
		return;
	}

	AMyPlayerController* PlayerController = GetMyPlayerController();
	if (!PlayerController)
	{
		return;
	}

	// 2Dゲームフェーズに遷移する
	SetPhase(EGamePhase::EGP_2DGame);

	if (ActiveSkipGuideWidget)
	{
		// スキップガイドウィジェットを削除する
		ActiveSkipGuideWidget->RemoveFromParent();
		ActiveSkipGuideWidget = nullptr;
	}

	UDreamGameWidget* Widget = CreateWidget<UDreamGameWidget>(PlayerController, DreamGameWidgetClass);
	if (!Widget)
	{
		return;
	}

	// クリアイベントをバインドする
	Widget->OnDreamGameFinished.AddUObject(this, &APlayerGameMode::HandleDreamGameFinished);

	// ウィジェットをビューポートに追加する
	Widget->AddToViewport();
	ActiveDreamGameWidget = Widget;
}

void APlayerGameMode::StartIntroCutscene()
{
	if (IntroCutscene && CutsceneManager)
	{
		// 2Dイントロムービーのフェーズに遷移する
		SetPhase(EGamePhase::EGP_2DIntroMovie);

		// イントロムービーを再生する
		CutsceneManager->PlayCutscene(IntroCutscene);

		// スキップガイドウィジェットを表示する
		ActiveSkipGuideWidget = CreateWidget<UUserWidget>(GetMyPlayerController(), SkipGuideWidgetClass);
		if (ActiveSkipGuideWidget)
		{
			ActiveSkipGuideWidget->AddToViewport();
		}
	}
}

void APlayerGameMode::StartWakeCutscene()
{
	if (WakeCutscene && CutsceneManager)
	{
		// 起床ムービー（2Dゲーム→3Dゲーム）のフェーズに遷移する
		SetPhase(EGamePhase::EGP_2DTo3DMovie);

		// 操作キャラにViewTargetを切り替える
		if (AMyPlayerController* PlayerController = GetMyPlayerController())
		{
			if (APawn* Pawn = PlayerController->GetPawn())
			{
				PlayerController->SetViewTarget(Pawn);

				if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(Pawn))
				{
					// 起床ムービーの開始時にキャラを起こす
					PlayerCharacter->WakeUp();
				}
			}
		}

		// 起床ムービーを再生する
		CutsceneManager->PlayCutscene(WakeCutscene);

		// スキップガイドウィジェットを表示する
		ActiveSkipGuideWidget = CreateWidget<UUserWidget>(GetMyPlayerController(), SkipGuideWidgetClass);
		if (ActiveSkipGuideWidget)
		{
			ActiveSkipGuideWidget->AddToViewport();
		}
	}
}

void APlayerGameMode::HandleDreamGameFinished(bool bSuccess)
{
	if (bSuccess)
	{
		// 2Dゲームクリア時のみウィジェットを削除する（失敗時はそのまま上書きする）
		if (ActiveDreamGameWidget)
		{
			// クリアイベントのバインドを解除する
			ActiveDreamGameWidget->OnDreamGameFinished.RemoveAll(this);

			// ウィジェットをビューポートから削除する
			ActiveDreamGameWidget->RemoveFromParent();
			ActiveDreamGameWidget = nullptr;
		}

		// 起床ムービー（2Dゲーム→3Dゲーム）を再生する
		StartWakeCutscene();
	}
	else
	{
		ShowFailWidget();
	}
}

void APlayerGameMode::ShowResultWidget()
{
	SetPhase(EGamePhase::EGP_Result);
	OnGameCleared.Broadcast();

	if (ResultWidgetClass)
	{
		AMyPlayerController* PlayerController = GetMyPlayerController();
		if (PlayerController)
		{
			PlayerController->OpenMenuWidget(ResultWidgetClass);
		}
	}
}

void APlayerGameMode::ShowFailWidget()
{
	SetPhase(EGamePhase::EGP_Result);

	if (FailWidgetClass)
	{
		AMyPlayerController* PlayerController = GetMyPlayerController();
		if (PlayerController)
		{
			PlayerController->OpenMenuWidget(FailWidgetClass);
		}
	}
}

void APlayerGameMode::SetPhaseWidgetInteraction(bool bEnabled)
{
	if (ActiveDreamGameWidget)
	{
		// ウィジェットの表示状態を切り替える
		ActiveDreamGameWidget->SetVisibility(
			bEnabled ? ESlateVisibility::Visible : ESlateVisibility::HitTestInvisible);

		// 復帰後、クリアボタンにフォーカスを当てる
		if (bEnabled)
		{
			ActiveDreamGameWidget->FocusCompletedButton();
		}
	}
}

void APlayerGameMode::SkipCurrentCutscene()
{
	if (CutsceneManager)
	{
		CutsceneManager->SkipCutscene();
	}
}

AMyPlayerController* APlayerGameMode::GetMyPlayerController() const
{
	return Cast<AMyPlayerController>(GetWorld()->GetFirstPlayerController());
}

void APlayerGameMode::HandleIntroCutsceneFinished()
{
	EnterDreamGame();
}

void APlayerGameMode::HandleWakeCutsceneFinished()
{
	// 現在のフェーズが起床（2Dto3D）ムービーでない場合は何もしない
	if (CurrentPhase != EGamePhase::EGP_2DTo3DMovie)
	{
		return;
	}

	// 3Dゲームフェーズに遷移する
	SetPhase(EGamePhase::EGP_3DGame);

	AMyPlayerController* PlayerController = GetMyPlayerController();
	if (PlayerController)
	{
		APawn* Pawn = PlayerController->GetPawn();
		if (Pawn)
		{
			// カメラをキャラの向きへ合わせる
			FRotator NewControlRotation = Pawn->GetActorRotation();
			PlayerController->SetControlRotation(NewControlRotation);

			// カメラのブレンドを設定する
			PlayerController->SetViewTargetWithBlend(Pawn, WakeCameraBlendTime);
		}
	}

	// スキップガイドがあれば削除する
	if (ActiveSkipGuideWidget)
	{
		// スキップガイドウィジェットを削除する
		ActiveSkipGuideWidget->RemoveFromParent();
		ActiveSkipGuideWidget = nullptr;
	}
}

void APlayerGameMode::BindRetrySubsystem()
{
	URetrySubsystem* RetrySubsystem = GetWorld()->GetSubsystem<URetrySubsystem>();
	if (!RetrySubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerGameMode: RetrySubsystem not found. Game over screen will not be shown."));
		return;
	}

	// RetrySubsystemのOnGameOverイベントにHandleGameOver関数をバインドする（ゲームオーバー時にHandleGameOverが呼ばれるようになる）
	RetrySubsystem->OnGameOver.AddDynamic(this, &APlayerGameMode::HandleGameOver);
}

void APlayerGameMode::HandleGameOver()
{
	// ゲームオーバー時にFailWidgetを表示する
	ShowFailWidget();
}