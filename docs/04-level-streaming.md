# 04. レベルストリーミング

[← README に戻る](../README.md)

ステージを「常駐するメインレベル」と「進行に合わせて読み込むサブレベル」に分けています。

<!--
📷 **[仮置き] エディタのスクリーンショット**：レベルウィンドウに `L_Main` とサブレベル（Home / Street / School）が並んでいる画面。
置き場所：`docs/images/04-levels.png`
-->
<!-- ![レベルの構成](images/04-levels.png) -->


## やりたかったこと

- 家・外・学校を、すべて同時に読み込んだままにしたくない（最適化）。
- 進行は一方向で、ステージの区切りがはっきりしている。その形に合った方法を選びたい。


## 仕組み

```mermaid
flowchart LR
    M["L_Main（常駐）<br>プレイヤー・空・光"]
    M --- H["Home<br>家"]
    M --- S["Street<br>外"]
    M --- C["School<br>学校"]
    H -- "出口の手前で<br>次を読み込む" --> S
    S -- "通過後に<br>前を解放" --> C
```

1. `L_Main` が常駐し、プレイヤー・空・光などの環境を1つだけ持つ。
2. ステージの境目に `AStageTransitionTrigger` を置く。
3. プレイヤーが入ると、`UStageStreamingSubsystem` がサブレベルを読み込む、または解放する。
4. 読み込みは非同期なので、ゲームは止まらない。


## コード

### 置くだけの切り替えトリガー

`AStageTransitionTrigger` は [01 の `APlayerTrigger`](01-trigger-and-gimmick.md) の子です。対象のステージ名と、読み込みか解放かを選ぶだけで使えます。

[`StageTransitionTrigger.cpp`](../just_leave_bed/Private/Items/StageTransitionTrigger.cpp)

```cpp
void AStageTransitionTrigger::OnPlayerEnter(APlayerCharacter* Player)
{
	UStageStreamingSubsystem* StageStreamingSubsystem = GetGameInstance()->GetSubsystem<UStageStreamingSubsystem>();
	if (!StageStreamingSubsystem)
	{
		return;
	}

	// bIsPreloadの値に応じてレベルをロードまたはアンロードする
	if (bIsPreload)
	{
		StageStreamingSubsystem->LoadStage(TargetStageName);
	}
	else
	{
		StageStreamingSubsystem->UnloadStage(TargetStageName);
	}
}
```


### 非同期の読み込み

[`StageStreamingSubsystem.cpp`](../just_leave_bed/Private/System/StageStreamingSubsystem.cpp)

```cpp
void UStageStreamingSubsystem::LoadStage(FName StageName)
{
	FLatentActionInfo LatentInfo;
	LatentInfo.CallbackTarget = this;
	LatentInfo.ExecutionFunction = FName("OnStageLoaded");
	LatentInfo.UUID = NextUUID++;   // 同一UUIDのLatentアクションは進行中の再呼び出しが無視される
	LatentInfo.Linkage = 0;

	PendingLoadStage = StageName;

	// bShouldBlockOnLoadをfalseに設定して,ロード完了を待たずにゲームを動かし続ける(非同期)
	UGameplayStatics::LoadStreamLevel(this, StageName, true, false, LatentInfo);
}
```


## こうした理由

- **World Partition を使わなかった理由**：World Partition は、広い1枚のマップを自動で分割する仕組みです。このゲームはオープンワールドではなく、ステージの区切りが明確です。必要なステージだけを自分で読み込む従来の方式のほうが、形に合うと判断しました。
- **環境をメインレベルに置いた理由**：空や光をサブレベルに入れると、2つのステージが同時に読み込まれている間、二重になります。
- **呼び出しごとに番号を振っている理由**：エンジンの仕様で、同じ番号の処理が進行中だと、次の呼び出しは無視されます。読み込みと解放が近いタイミングで起きても動くように、毎回違う番号にしています。


## 結果として得られた利点

当初の狙いは最適化でしたが、ステージがサブレベル単位で独立したことで、**ステージの差し替え**もできるようになりました。

外（Street）は、今は簡易版のステージです。広いステージを作ったら、サブレベルを入れ替えるだけで切り替えられます。前後の家と学校には手を入れずに済みます。

<!--
📷 **[仮置き] Street のスクリーンショット**：現在の簡易版の外のステージ。
置き場所：`docs/images/04-street.png`
-->
<!-- ![Street（簡易版）](images/04-street.png) -->


## 足すときの手順

- **ステージの追加**：サブレベルを作って `L_Main` に登録し、境目に切り替えトリガーを2つ（読み込み用・解放用）置く。
- **ステージの差し替え**：トリガーの `TargetStageName` を、新しいサブレベルの名前に変える。
