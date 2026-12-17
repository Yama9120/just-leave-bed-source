# 01. 派生する設計

[← README に戻る](../README.md)

「プレイヤーが範囲に入ったら何かする」という1つの土台から、ドア・チェックポイント・ギミックなどを派生させています。ギミックはそこからさらに派生させています。

<!--
📷 **[仮置き] ギミックの動画か GIF**：帽子が飛んできてキャッチする場面、車を避ける場面、壁が出て消える場面のどれか（10秒ほど）。
置き場所：`docs/images/01-gimmick.gif`（動画なら YouTube の URL をここに貼る）
-->
<!-- ![ギミックの例](images/01-gimmick.gif) -->


## やりたかったこと

- ギミックを増やすたびに、当たり判定や「二重に始まらない」処理を書き直したくない。
- レベルに置いて数値を変えるだけで、新しい場面を作りたい。


## 仕組み

```mermaid
classDiagram
    direction LR
    APlayerTrigger <|-- AGimmick
    APlayerTrigger <|-- AMovingObject
    APlayerTrigger <|-- ADoor
    APlayerTrigger <|-- ACheckpoint
    AGimmick <|-- ALauncher
    AGimmick <|-- ABlockingWall
    AMovingObject <|-- AEquipItem
```

1. `APlayerTrigger` が当たり判定の箱を持ち、プレイヤーが入ったら `OnPlayerEnter()` を呼ぶ。
2. 子クラスは `OnPlayerEnter()` の中身（何をするか）だけを書く。
3. `AGimmick` は `OnPlayerEnter()` を `final` で上書きし、「有効か」「実行中でないか」を確かめてから `Start()` を呼ぶ。
4. ギミックの子（`ALauncher` など）は `Start()` と `StopGimmick()` の中身だけを書く。


## コード

### 土台：範囲に入ったことを子へ伝える

[`PlayerTrigger.cpp`](../just_leave_bed/Private/Items/PlayerTrigger.cpp)

```cpp
void APlayerTrigger::OnBoxBeginOverlap(/* 省略 */)
{
	// 重なったアクターがプレイヤーキャラクターかどうかを確認
	APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor);
	if (Player)
	{
		OnPlayerEnter(Player);   // virtual。子クラスの中身が呼ばれる
	}
}
```


### ギミック：入口と状態管理を親に固定する

[`Gimmick.h`](../just_leave_bed/Public/Gimmicks/Gimmick.h) ／ [`Gimmick.cpp`](../just_leave_bed/Private/Gimmicks/Gimmick.cpp)

```cpp
// 子クラスが入口を書き換えられないように final にしている
virtual void OnPlayerEnter(APlayerCharacter* Player) override final;
```

```cpp
void AGimmick::OnPlayerEnter(APlayerCharacter* Player)
{
	if (!bEnabled)
	{
		return;             // 無効なら何もしない
	}
	else if (bRunning)
	{
		return;             // 実行中なら二重に始めない
	}
	else
	{
		bRunning = true;
		Start();            // 中身は子クラス（C++ でも Blueprint でも書ける）
	}
}
```

リセットも親が受け持ちます。チェックポイント到達時とミスからの復帰時に、全ギミックが自分で待機状態に戻ります。

```cpp
void AGimmick::HandleSectionEnd()
{
	bEnabled = bStartEnabled;
	if (!bRunning)
	{
		return;
	}
	else
	{
		// フラグは基底で戻す（BPでStopGimmickを上書きしても戻し忘れないように）
		bRunning = false;
		StopGimmick();
	}
}
```


### ギミック同士の連携：完了の合図だけを聞く

`ABlockingWall` は、指定したギミックの完了を聞いて壁を消します。相手が何のギミックかは知りません。

[`BlockingWall.cpp`](../just_leave_bed/Private/Gimmicks/BlockingWall.cpp)

```cpp
// ターゲットのギミックが完了したときに呼ばれるデリゲートを登録する
TargetGimmick->OnCompleted.AddDynamic(this, &ABlockingWall::HandleTargetCompleted);
```

あとから足した `AGuideTrigger`（次の指示を出すトリガー）も、同じ合図を聞いています。ギミックが完了したら「次はここへ向かえ」と表示します。ギミック側のコードは変えていません。

[`GuideTrigger.cpp`](../just_leave_bed/Private/Items/GuideTrigger.cpp)

```cpp
// ターゲットのギミックが完了したときに文言を出す
TargetGimmick->OnCompleted.AddDynamic(this, &AGuideTrigger::HandleTargetCompleted);
```


## 数値だけで作れる場面

発射地点（[`ALaunchPoint`](../just_leave_bed/Public/Gimmicks/LaunchPoint.h)）の設定は4つです。

| 設定 | 意味 |
|---|---|
| `ObjectClass` | 何を出すか（車、帽子などの子 BP） |
| `Delay` | 最初の1発までの遅れ |
| `Interval` | 発射の間隔。0 なら1発だけ |
| `Count` | 発射の回数。`Interval` が 0 より大きく `Count` が 0 なら、出し続ける |

これを組み合わせて、C++ を書き足さずに次の場面を作っています。

| 場面 | 使う部品 | 設定 |
|---|---|---|
| 車を避ける | Launcher ＋ 発射地点 ＋ 車 | 重力 0 で直進。出し続ける。`Delay` をずらして車線ごとにタイミングを変える |
| 装備品をキャッチ | Launcher ＋ 発射地点 ＋ 装備品 | 重力ありで放物線。個数を指定。全部出て消えたら完了 |
| 進路妨害 | 壁 ＋ 上の Launcher | 壁の `TargetGimmick` に Launcher を指定。完了で壁が消える |

<!--
📷 **[仮置き] エディタのスクリーンショット**：レベルに Launcher と発射地点を置き、詳細パネルに `Delay` / `Interval` / `Count` が見えている画面。
置き場所：`docs/images/01-editor.png`
-->
<!-- ![エディタでの設定](images/01-editor.png) -->


## こうした理由

- **入口を `final` にした理由**：子クラスごとに「二重起動の防止」を書くと、書き忘れが起きます。親で1回だけ書き、子は書き換えられないようにしました。
- **`Start` を Blueprint でも書けるようにした理由**：演出だけのギミックなら、C++ を書かずに Blueprint だけで足せるようにするためです（`BlueprintNativeEvent`）。
- **インターフェースではなく継承にした理由**：対象がすべて「範囲に入ったら反応するアクター」で、共通の親を持てたためです。


## 足すときの手順

- **新しいギミック**：`AGimmick` を継承し、`Start()` と `StopGimmick()` を書く。終わったら `CompleteGimmick()` を呼ぶ。
- **新しい飛んでくる物**：`AMovingObject`（または `AEquipItem`）の子 BP を作り、メッシュ・速度・重力を変える。
- **新しい場面**：既存の部品をレベルに置き、数値と参照先を選ぶ。
