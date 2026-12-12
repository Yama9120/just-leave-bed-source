// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/GuidePin.h"
#include "System/GuideSubsystem.h"

void AGuidePin::OnPlayerEnter(APlayerCharacter* Player)
{
	UGuideSubsystem* GuideSubsystem = GetWorld()->GetSubsystem<UGuideSubsystem>();
	if (!GuideSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("GuidePin: GuideSubsystem not found. Guide will not advance to the next pin."));
		return;
	}

	// このピンに到達したことを通知する
	GuideSubsystem->ReachPin(this);
}

void AGuidePin::OnTargetStateChanged_Implementation(bool bIsTarget)
{
}
