// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/StageProgressWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/ProgressBar.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/Spacer.h"

void UStageProgressWidget::SetupSections(int32 Count)
{
	SectionCount = Count;

	// 仮の要素を消してから、「空白」と「マーカー」を交互に並べる（マーカーは区間の境目＝チェックポイントの位置に来る）
	SectionBox->ClearChildren();

	for (int32 i = 0; i < SectionCount; i++)
	{
		// 区間1つ分の空白（Fill にすると空白どうしが同じ幅になり、マーカーが等間隔に並ぶ）
		USpacer* SectionSpacer = WidgetTree->ConstructWidget<USpacer>();
		UHorizontalBoxSlot* SpacerSlot = SectionBox->AddChildToHorizontalBox(SectionSpacer);
		SpacerSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

		// 最後の区間の後ろはゴールなので、マーカーは置かない
		if (i < SectionCount - 1)
		{
			UImage* MarkerImage = WidgetTree->ConstructWidget<UImage>();
			MarkerImage->SetBrush(MarkerBrush);
			UHorizontalBoxSlot* MarkerSlot = SectionBox->AddChildToHorizontalBox(MarkerImage);
			MarkerSlot->SetVerticalAlignment(VAlign_Center);
		}
	}
}

void UStageProgressWidget::SetReached(int32 Reached, bool bInstant)
{
	// 到達した番号を、バー全体に対する割合に変換する（整数除算にならないよう float にする）
	TargetRatio = static_cast<float>(Reached) / SectionCount;

	if (bInstant)
	{
		DisplayRatio = TargetRatio;
	}
}

void UStageProgressWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// 表示中の割合を徐々に変化させる
	DisplayRatio = FMath::FInterpTo(DisplayRatio, TargetRatio, InDeltaTime, MoveSpeed);

	// 塗りとアイコンの位置を表示中の割合に合わせる
	FillBar->SetPercent(DisplayRatio);

	// バーとアイコンの幅を取得する（作られた直後はレイアウト前で 0 のことがあるので、毎フレーム取得する）
	const float BarWidth = FillBar->GetCachedGeometry().GetLocalSize().X;
	const float IconWidth = PositionIcon->GetCachedGeometry().GetLocalSize().X;

	// アイコンの中心が、バー上の表示中の割合の位置に来るようにずらす
	const float IconX = BarWidth * DisplayRatio - IconWidth * 0.5f;
	PositionIcon->SetRenderTranslation(FVector2D(IconX, 0.0f));
}
