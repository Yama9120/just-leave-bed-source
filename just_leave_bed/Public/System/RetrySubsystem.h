// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "RetrySubsystem.generated.h"

class APlayerCharacter;
class APlayerController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameOver);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCheckpointReached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRetryStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLivesChanged, int32, Lives);

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API URetrySubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void HandleResult(FGameplayTag ResultTag);
	void RegisterCheckpoint(const FTransform& Transform, int32 Number);

	// ミス処理の最中か（ミスで物が消えたことを、ギミックが完了と判定しないために使う）
	bool IsMissInProgress() const { return bMissInProgress; }
	// 現在のライフ数を返す（HUD の初期表示に使う）
	int32 GetLives() const { return CurrentLives; }
	// 到達済みのチェックポイントの番号を返す（進行度の表示に使う）
	int32 GetReachedCheckpoint() const { return ReachedCheckpoint; }

	UPROPERTY(BlueprintAssignable)
	FOnGameOver OnGameOver;
	UPROPERTY(BlueprintAssignable)
	FOnCheckpointReached OnCheckpointReached;
	UPROPERTY(BlueprintAssignable)
	FOnRetryStarted OnRetryStarted;
	UPROPERTY(BlueprintAssignable)
	FOnLivesChanged OnLivesChanged;

private:
	void StartMissSequence();
	void BeginVanishSequence();
	void BeginAppearSequence();
	void EndMissSequence();
	void RespawnPlayer();
	void SetLives(int32 NewLives);

	APlayerCharacter* FindPlayerCharacter() const;
	APlayerController* FindPlayerController() const;

	bool bMissInProgress = false;
	FTransform RespawnTransform;

	float DeathDuration = 0.4f;  // 倒れ始めてから消えるまでの時間（秒）
	float VanishDuration = 0.3f; // 消えてから現れるまでの時間（秒）
	float AppearDuration = 0.3f; // 現れてから操作を戻すまでの時間（秒）
	FTimerHandle MissTimerHandle;

	int32 MaxLives = 5;            // 最大ライフ数
	int32 CurrentLives = MaxLives; // 現在のライフ数
	int32 ReachedCheckpoint = 0;   // 到達済みのチェックポイントの番号
};
