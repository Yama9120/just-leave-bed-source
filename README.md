# Just Leave Bed - (Only Source Code)

本作『ただ布団から出たいだけ（Just Leave Bed）』のソースコードです。
本リポジトリは、開発用プライベートリポジトリからCI/CD（GitHub Actions）を用いて、**`Source/` ディレクトリ内のコードのみを自動抽出して同期**しています。
UIレイアウトやレベルデザインなどのBlueprint実装部分は、本アーキテクチャの上に構築されています。

![Just Leave Bed](docs/images/main.png)


## どんなゲームか

「朝のあるある」のギミックをいくつもクリアしていくゲームです。個人開発で、Unreal Engine 5.6 の C++ と Blueprint で作っています。

- 眠気と戦う **2D の夢パート** と、身支度をして学校へ向かう **3D パート** で構成
- 飛んでくる物を避け、忘れ物をキャッチしながらゴールを目指すタイムアタック形式

|  | リンク |
|---|---|
| プレイ動画（開発途中） | https://youtu.be/_3o70XOqAl8 |
| 技術記事（Qiita） | [しゃがみに連動してカメラを滑らかに下げる](https://qiita.com/80ryu/items/27aa8c02e4e08dbcb97c) ／ [サンプルの Foot IK が坂道でカクつくことを防ぐ](https://qiita.com/80ryu/items/63de7f5e2acc13535ab6) |


| タイトル | 2D 夢パート | 3D パート | リザルト |
|---|---|---|---|
| ![](docs/images/flow-title.png) | ![](docs/images/flow-2d.png) | ![](docs/images/flow-3d.png) | ![](docs/images/flow-result.png) |


## 設計で意識したこと

**拡張性を意識した設計**です。ステージやギミックの量を増やす前に、「後から足すときに、既存のコードを触らずに済む土台」を先に作りました。

役割の分担は次のとおりです。

- **C++**：仕組みとルール（基底クラス、状態の管理、通知）
- **Blueprint**：数値・見た目・配置（子 BP でメッシュや速度を変える、レベルに置く）


## こだわった点

| # | テーマ | 一言でいうと | 解説 |
|---|---|---|---|
| 1 | 派生する設計 | 「範囲に入ったら何かする」を土台に、派生からさらに派生させる | [docs/01](docs/01-trigger-and-gimmick.md) |
| 2 | 結果の通知 | 送る側と聞く側が、互いを知らずに済む | [docs/02](docs/02-result-notification.md) |
| 3 | キャラクター構成 | 見た目とアニメーションを分ける | [docs/03](docs/03-character-visual-mesh.md) |
| 4 | レベルストリーミング | ステージ単位で読み込み、差し替える | [docs/04](docs/04-level-streaming.md) |
| 5 | 段差でのガクつき解消 | 1フレームの瞬間移動だけを打ち消す | [docs/05](docs/05-step-smoothing.md) |


## クラス構成

```mermaid
classDiagram
    direction LR
    class APlayerTrigger {
        +OnPlayerEnter()
        +OnPlayerExit()
    }
    class AGimmick {
        <<Abstract>>
        +Start()
        +StopGimmick()
        +OnCompleted
    }
    class AMovingObject {
        <<Abstract>>
        +Notify(Tag)
    }
    APlayerTrigger <|-- ADoor
    APlayerTrigger <|-- ACheckpoint
    APlayerTrigger <|-- AStageTransitionTrigger
    APlayerTrigger <|-- AGoal
    APlayerTrigger <|-- ABaseItem
    APlayerTrigger <|-- AGuideTrigger
    APlayerTrigger <|-- AGuidePin
    APlayerTrigger <|-- AGimmick
    APlayerTrigger <|-- AMovingObject
    AGimmick <|-- ALauncher
    AGimmick <|-- ABlockingWall
    AMovingObject <|-- AEquipItem
    ALauncher o-- ALaunchPoint : 発射地点を複数持つ
    ALaunchPoint ..> AMovingObject : 生成する
    ABlockingWall ..> AGimmick : 完了を聞く
    AMovingObject ..> UResultReceiver : 結果を報告
    UResultReceiver ..> URetrySubsystem : デリゲートで通知
    AGuideTrigger ..> AGimmick : 完了を聞く
    AGuideTrigger ..> UGuideSubsystem : 指示を出す
    AGuidePin ..> UGuideSubsystem : 到達を伝える
    URetrySubsystem ..> UHUDWidget : デリゲートで通知
    UGuideSubsystem ..> UHUDWidget : デリゲートで通知
```

土台を作ったあとに足したのが、案内（`AGuideTrigger` / `AGuidePin`）と HUD です。どちらも既存のクラスは変更せず、`APlayerTrigger` の子を足し、すでにあるデリゲートに登録するだけで作れました。

| クラス | 役割 | コード | 解説 |
|---|---|---|---|
| `APlayerTrigger` | プレイヤーが範囲に入った／出たを子へ伝える土台 | [.h](just_leave_bed/Public/Items/PlayerTrigger.h) / [.cpp](just_leave_bed/Private/Items/PlayerTrigger.cpp) | [01](docs/01-trigger-and-gimmick.md) |
| `AGimmick` | 開始・実行中・完了・リセットを共通化 | [.h](just_leave_bed/Public/Gimmicks/Gimmick.h) / [.cpp](just_leave_bed/Private/Gimmicks/Gimmick.cpp) | [01](docs/01-trigger-and-gimmick.md) |
| `ALauncher` / `ALaunchPoint` | 発射地点から物を出す。出し方は数値で決める | [.h](just_leave_bed/Public/Gimmicks/LaunchPoint.h) / [.cpp](just_leave_bed/Private/Gimmicks/LaunchPoint.cpp) | [01](docs/01-trigger-and-gimmick.md) |
| `ABlockingWall` | 壁を出し、相手のギミックが完了したら消す | [.h](just_leave_bed/Public/Gimmicks/BlockingWall.h) / [.cpp](just_leave_bed/Private/Gimmicks/BlockingWall.cpp) | [01](docs/01-trigger-and-gimmick.md) |
| `AMovingObject` / `AEquipItem` | 飛んでくる物体／ボタンで装備できる物体 | [.h](just_leave_bed/Public/Gimmicks/MovingObject.h) / [.cpp](just_leave_bed/Private/Gimmicks/MovingObject.cpp) | [02](docs/02-result-notification.md) |
| `UResultReceiver` | 結果を受け取る窓口。演出を出して通知する | [.h](just_leave_bed/Public/Characters/ResultReceiver.h) / [.cpp](just_leave_bed/Private/Characters/ResultReceiver.cpp) | [02](docs/02-result-notification.md) |
| `URetrySubsystem` | 残機・チェックポイント・ミスからの復帰 | [.h](just_leave_bed/Public/System/RetrySubsystem.h) / [.cpp](just_leave_bed/Private/System/RetrySubsystem.cpp) | [02](docs/02-result-notification.md) |
| `AGuideTrigger` / `AGuidePin` | 範囲に入ったとき、またはギミックの完了時に、次の指示と目的地を出す | [.h](just_leave_bed/Public/Items/GuideTrigger.h) / [.cpp](just_leave_bed/Private/Items/GuideTrigger.cpp) | [01](docs/01-trigger-and-gimmick.md) |
| `UGuideSubsystem` | 表示中の指示と、今の目的地を管理して通知する | [.h](just_leave_bed/Public/System/GuideSubsystem.h) / [.cpp](just_leave_bed/Private/System/GuideSubsystem.cpp) | [02](docs/02-result-notification.md) |
| `UHUDWidget` | 残機・進行度・指示・コンパスの表示。通知を聞いて更新するだけ | [.h](just_leave_bed/Public/UI/HUD/HUDWidget.h) / [.cpp](just_leave_bed/Private/UI/HUD/HUDWidget.cpp) | [02](docs/02-result-notification.md) |
| `APlayerCharacter` | 2つのメッシュの構成、段差の補間 | [.h](just_leave_bed/Public/Characters/PlayerCharacter.h) / [.cpp](just_leave_bed/Private/Characters/PlayerCharacter.cpp) | [03](docs/03-character-visual-mesh.md) / [05](docs/05-step-smoothing.md) |
| `UStageStreamingSubsystem` | サブレベルの読み込み・解放 | [.h](just_leave_bed/Public/System/StageStreamingSubsystem.h) / [.cpp](just_leave_bed/Private/System/StageStreamingSubsystem.cpp) | [04](docs/04-level-streaming.md) |


## 現在の状況

タイトルからリザルトまで、一通り遊べる状態です。量はこれから増やします。

| 項目 | 状況 |
|---|---|
| ゲームの一連の流れ（タイトル → 2D → 3D → リザルト） | 実装済み |
| 3D パートのギミック（避ける・キャッチする・進路妨害） | 実装済み。種類と配置を増やす予定 |
| 2D 夢パート | 枠と、ミニゲーム1種のみ。ミニゲームは今後追加 |
| 2D から 3D への切り替え（ムービーからそのまま操作へ） | 実装済み |
| HUD（残機、進行度、指示と目的地のコンパス、操作ガイド） | 実装済み |
| 装備できるタイミングの表示 | 未実装 |
| 外（Street）のステージ | 簡易版。広いステージに差し替える予定 |


### 自作ではない部分

- **VRM の読み込みと姿勢のリターゲット**：プラグイン [VRM4U](https://github.com/ruyo/VRM4U) の機能を利用しています。工夫したのは、見た目と動きを分ける構成と、装備品を付ける位置です（[docs/03](docs/03-character-visual-mesh.md)）。
- **アニメーションと Foot IK**：UE5 のサンプル（マネキン）を利用し、一部を調整しています。


## 開発環境

- Unreal Engine 5.6
- C++ / Blueprint
- VRM4U
