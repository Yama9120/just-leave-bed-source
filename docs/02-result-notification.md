# 02. 結果の通知

[← README に戻る](../README.md)

飛んでくる物体の結果（取れた・当たった・取り逃した）を、エフェクトやミス処理へ伝える仕組みです。送る側と聞く側が、互いを知らずに済むようにしています。

<!--
📷 **[仮置き] 動画か GIF**：帽子をキャッチしてエフェクトが出る場面と、車に当たって倒れる場面（合わせて10秒ほど）。
置き場所：`docs/images/02-result.gif`
-->
<!-- ![結果の通知の例](images/02-result.gif) -->


## やりたかったこと

- 物体の種類が増えても、受け取る側のコードを変えたくない。
- 結果に反応する処理（エフェクト、残機、今後の UI など）を、後から足せるようにしたい。


## 仕組み

```mermaid
flowchart TD
    A["飛んでくる物体<br>AMovingObject / AEquipItem"] -- "直接呼び出し<br>Receive(タグ, 位置)" --> B["結果レシーバー<br>UResultReceiver"]
    B --> C["エフェクト表示<br>DataAsset の対応表から引く"]
    B -- "デリゲート<br>OnResult" --> D["ミス処理<br>URetrySubsystem"]
    B -. "デリゲート<br>OnResult" .-> E["今後の聞き手<br>登録するだけで追加"]
```

1. 物体は、結果を GameplayTag で表し、プレイヤーに付いた `UResultReceiver` へ報告する。
2. レシーバーは、タグに対応するエフェクトを対応表から引いて出す。
3. レシーバーは、`OnResult` デリゲートで結果を知らせる。
4. 聞き手（今は `URetrySubsystem`）は、失敗のタグなら残機を減らす。


## コード

### 結果はタグで表す

[`ResultTags.cpp`](../just_leave_bed/Private/Gimmicks/ResultTags.cpp)

```cpp
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Equip,    "Result.Equip",     "Equipped the item before failing");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(Fail,     "Result.Fail",      "Failed to the item");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(FailHit,  "Result.Fail.Hit",  "Hit the player");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(FailMiss, "Result.Fail.Miss", "Missed: hit the floor or a wall, or expired before being equipped");
```

`Result.Fail.Hit` と `Result.Fail.Miss` は、どちらも `Result.Fail` の子です。


### 送る側：窓口は1つだけ

[`MovingObject.cpp`](../just_leave_bed/Private/Gimmicks/MovingObject.cpp)

```cpp
void AMovingObject::Notify(FGameplayTag Tag)
{
	// すでに通知済みの場合は何もしない（報告は1物体につき1回）
	if (bNotified)
	{
		return;
	}
	bNotified = true;

	APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (Player)
	{
		UResultReceiver* Receiver = Player->GetResultReceiver();
		if (Receiver)
		{
			Receiver->Receive(Tag, GetActorLocation());
		}
	}
}
```


### 窓口：演出を出して、知らせる

[`ResultReceiver.cpp`](../just_leave_bed/Private/Characters/ResultReceiver.cpp)

```cpp
void UResultReceiver::Receive(FGameplayTag Result, FVector Location)
{
	if (Table)
	{
		// タグに対応するエフェクトをテーブルから取得し、存在すればスポーンする
		UNiagaraSystem* Effect = Table->Find(Result);
		if (Effect)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Effect, Location);
		}
	}

	// 演出の有無に関係なく、結果は必ず通知する
	OnResult.Broadcast(Result);
}
```


### 聞く側：親タグで判定する

[`RetrySubsystem.cpp`](../just_leave_bed/Private/System/RetrySubsystem.cpp)

```cpp
void URetrySubsystem::HandleResult(FGameplayTag ResultTag)
{
	bool bIsFail = ResultTag.MatchesTag(ResultTags::Fail);   // Fail.Hit も Fail.Miss も true

	if (bIsFail && !bMissInProgress)
	{
		StartMissSequence();
	}
}
```

聞き手の登録は1行です（[`PlayerCharacter.cpp`](../just_leave_bed/Private/Characters/PlayerCharacter.cpp)）。

```cpp
ResultReceiver->OnResult.AddDynamic(RetrySubsystem, &URetrySubsystem::HandleResult);
```


## こうした理由

- **タグにした理由**：物体の種類ごとに `if` で分岐すると、物体を足すたびに受け取る側を直すことになります。タグなら、対応表に1行足すだけです。親タグで判定できるので、失敗の種類を増やしてもミス処理は変わりません。
- **報告は直接呼び出し、通知はデリゲートにした理由**：物体からレシーバーへは、宛先が1つに決まっているので直接呼びます。レシーバーから先は、聞き手が今後増えるのでデリゲートにしました。
- **実際に効いた場面**：最初はエフェクト表示だけでした。あとからミス処理（残機）を足したとき、物体もレシーバーも変更せず、聞き手を1行登録しただけで済みました。


## 同じ形で HUD を足した

あとから HUD（残機、進行度、指示、コンパス）を足したときも、同じ形を使いました。ゲームの状態を持つ側がデリゲートで知らせ、HUD は聞いて表示を変えるだけです。状態を持つ側は、HUD があることを知りません。

| 知らせる側 | デリゲート | HUD の表示 |
|---|---|---|
| `URetrySubsystem` | `OnLivesChanged` | 残機 |
| `URetrySubsystem` | `OnCheckpointReached` | 進行度のバー |
| `UGuideSubsystem` | `OnGuideChanged` | 指示の文言 |
| `UGuideSubsystem` | `OnTargetChanged` | コンパスの目的地 |

[`HUDWidget.cpp`](../just_leave_bed/Private/UI/HUD/HUDWidget.cpp)

```cpp
// 生成時点でのライフ数を反映する
HandleLivesChanged(RetrySubsystem->GetLives());

// ライフ数が変化したときに表示を更新する
RetrySubsystem->OnLivesChanged.AddDynamic(this, &UHUDWidget::HandleLivesChanged);
```

`OnCheckpointReached` は、もともとギミックのリセット用に作ったデリゲートです（[01](01-trigger-and-gimmick.md)）。進行度のバーは、そこに聞き手を1つ足しただけです。


## 足すときの手順

- **新しい結果の種類**：タグを1つ定義し、対応表（`UResultEffectTable`）にエフェクトを登録する。
- **新しい反応（例：スコア、UI）**：`OnResult` に関数を登録する。Blueprint からも登録できる。
