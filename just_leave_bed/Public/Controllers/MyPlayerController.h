// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UI/Menu/MenuTypes.h"
#include "MyPlayerController.generated.h"

class UInputAction;
class UPauseWidget;
class UBaseWidget;
class UHUDWidget;

/**
 *
 */
UCLASS()
class JUST_LEAVE_BED_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UUserWidget* OpenMenuWidget(TSubclassOf<UBaseWidget> WidgetClass);
	void CloseMenuWidget();
	void ApplyMenuInputMode(const FInputProfile& Profile, bool bPause);
	void RefreshInputProfile();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UHUDWidget> HUDWidgetClass;

private:
	void SkipCutscene();
	void PauseGame();
	void ApplyMappingContexts(const TArray<TObjectPtr<UInputMappingContext>>& MappingContexts);

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SkipCutsceneAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* PauseAction;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UPauseWidget> PauseWidgetClass;

	UPROPERTY()
	TObjectPtr<UBaseWidget> ActiveMenuWidget;
};
