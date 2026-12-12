// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/CompassBarWidget.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"

// マテリアルのパラメーター名
static const FName HeadingParam(TEXT("Heading"));
static const FName VisibleRatioParam(TEXT("VisibleRatio"));

void UCompassBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 帯のマテリアルを、値を書き換えられる動的マテリアルにする
	StripMaterial = StripImage->GetDynamicMaterial();
	if (!StripMaterial)
	{
		UE_LOG(LogTemp, Warning, TEXT("CompassBarWidget: Strip material not found. Compass will not rotate."));
		return;
	}

	// 表示する幅を、360° に対する割合で渡す（目的地マーカーと同じ HalfAngle を使う）
	StripMaterial->SetScalarParameterValue(VisibleRatioParam, HalfAngle * 2.0f / 360.0f);
}

void UCompassBarWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!StripMaterial)
	{
		return;
	}

	APlayerController* PlayerController = GetOwningPlayer();
	if (!PlayerController || !(PlayerController->PlayerCameraManager))
	{
		return;
	}

	// カメラの向き（Yaw）を 0〜360° にそろえ、帯の表示位置（0〜1）として渡す（Yaw 0 ＝ +X ＝ 北）
	const float CameraYaw = FRotator::ClampAxis(PlayerController->PlayerCameraManager->GetCameraRotation().Yaw);
	StripMaterial->SetScalarParameterValue(HeadingParam, CameraYaw / 360.0f);
}
