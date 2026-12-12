// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/CompassBarWidget.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Pawn.h"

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

	// 目的地の菱形を、カメラの向きに合わせて置く
	UpdateTargetMarker(CameraYaw);
}

void UCompassBarWidget::SetTarget(AActor* NewTarget)
{
	Target = NewTarget;
}

void UCompassBarWidget::UpdateTargetMarker(float CameraYaw)
{
	AActor* TargetActor = Target.Get();
	APawn* Player = GetOwningPlayerPawn();

	// 目的地がない（指示にピンがない、またはアンロードされた）ときは表示しない
	if (!TargetActor || !Player)
	{
		ShowOnlyMarker(nullptr);
		return;
	}

	// キャラから目的地への向き（Yaw）を求める
	const FVector ToTarget = TargetActor->GetActorLocation() - Player->GetActorLocation();
	const float TargetYaw = ToTarget.Rotation().Yaw;

	// カメラの向きとの差を -180〜180° で求める（プラスなら右）
	const float DeltaYaw = FMath::FindDeltaAngleDegrees(CameraYaw, TargetYaw);

	// 目的地が範囲より左にあるときは、左端に「≪＋菱形」を出す（範囲に戻るまで出し続ける）
	if (DeltaYaw < -HalfAngle)
	{
		ShowOnlyMarker(OffLeftMarker);
		return;
	}
	// 目的地が範囲より右にあるときは、右端に「菱形＋≫」を出す
	else if (DeltaYaw > HalfAngle)
	{
		ShowOnlyMarker(OffRightMarker);
		return;
	}
	// 範囲内なら、帯の中央から差に比例した分だけ横にずらして菱形を出す（帯の端が HalfAngle にあたる）
	else if (FMath::Abs(DeltaYaw) <= HalfAngle)
	{
		const float Width = StripImage->GetCachedGeometry().GetLocalSize().X;
		const float Offset = DeltaYaw / HalfAngle * Width * 0.5f;
		TargetMarker->SetRenderTranslation(FVector2D(Offset, 0.0f));
		ShowOnlyMarker(TargetMarker);
	}
}

void UCompassBarWidget::ShowOnlyMarker(UImage* Marker)
{
	// 範囲内の菱形・左端・右端のうち、指定した1つだけを表示する（nullptr ならすべて非表示）
	TargetMarker->SetVisibility(ESlateVisibility::Collapsed);
	OffLeftMarker->SetVisibility(ESlateVisibility::Collapsed);
	OffRightMarker->SetVisibility(ESlateVisibility::Collapsed);

	if (Marker)
	{
		Marker->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
}
