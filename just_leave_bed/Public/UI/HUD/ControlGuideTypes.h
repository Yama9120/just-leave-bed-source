#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ControlGuideTypes.generated.h"

USTRUCT(BlueprintType)
struct FControlGuideEntry
{
	GENERATED_BODY()

	// 操作の名前
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Label;

	// 並べるキー
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (RowType = "/Script/CommonUI.CommonInputActionDataBase"))
	TArray<FDataTableRowHandle> Actions;
};
