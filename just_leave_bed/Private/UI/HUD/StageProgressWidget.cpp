// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/HUD/StageProgressWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/ProgressBar.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Image.h"
#include "Components/Spacer.h"

void UStageProgressWidget::SetupSections(int32 Count)
{
	SectionCount = Count;

	// 仮の要素を消してから、「空白」と「マーカー」を交互に並べる（マーカーは区間の境目＝チェックポイントの位置に来る）
	SectionBox->ClearChildren();

	for (int32 i = 0; i < SectionCount; i++)
	{
		// 区間1つ分の空白（Fill にすると空白どうしが同じ高さになり、マーカーが等間隔に並ぶ）
		USpacer* SectionSpacer = WidgetTree->ConstructWidget<USpacer>();
		UVerticalBoxSlot* SpacerSlot = SectionBox->AddChildToVerticalBox(SectionSpacer);
		SpacerSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

		// 最後の区間の先はゴールなので、マーカーは置かない
		if (i < SectionCount - 1)
		{
			UImage* MarkerImage = WidgetTree->ConstructWidget<UImage>();
			MarkerImage->SetBrush(MarkerBrush);
			UVerticalBoxSlot* MarkerSlot = SectionBox->AddChildToVerticalBox(MarkerImage);
			MarkerSlot->SetHorizontalAlignment(HAlign_Center);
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

	// バーとアイコンの高さを取得する（作られた直後はレイアウト前で 0 のことがあるので、毎フレーム取得する）
	const float BarHeight = FillBar->GetCachedGeometry().GetLocalSize().Y;
	const float IconHeight = PositionIcon->GetCachedGeometry().GetLocalSize().Y;

	// アイコンの中心が、バー上の表示中の割合の位置に来るように上へずらす（画面の Y は下向きが正なので、上へはマイナス）
	const float IconY = BarHeight * DisplayRatio - IconHeight * 0.5f;
	PositionIcon->SetRenderTranslation(FVector2D(0.0f, -IconY));
}
