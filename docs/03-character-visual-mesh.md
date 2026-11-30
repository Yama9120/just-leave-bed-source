# 03. キャラクター構成

[← README に戻る](../README.md)

キャラクターは2つのメッシュを持っています。動きを担当するマネキン（非表示）と、見た目を担当する VRM モデルです。

<!--
📷 **[仮置き] 比較画像**：同じポーズの「マネキンを表示した状態」と「VRM を表示した状態」を横に並べる。または、エディタのコンポーネント一覧で `Mesh` の下に `VisualMesh` が付いている画面。
置き場所：`docs/images/03-meshes.png`
-->
<!-- ![2つのメッシュ](images/03-meshes.png) -->


## やりたかったこと

- UE5 のサンプル（マネキン）用のアニメーションと Foot IK を、そのまま使いたい。
- キャラクターの見た目を、後から差し替えられるようにしたい。


## 仕組み

```mermaid
flowchart TD
    A["Mesh（マネキン・非表示）<br>アニメーション・Foot IK・移動"] -- "毎フレーム姿勢を写す" --> B["VisualMesh（VRM）<br>見た目だけを担当"]
    B --> C["装備品<br>VRM 側のソケットに付ける"]
```

1. アニメーションと Foot IK は、すべてマネキンに対して動く。
2. VRM 側は、毎フレーム、マネキンの姿勢を自分の骨に写す（VRM4U の Retarget Pose From Mesh）。
3. 装備品は、見えている VRM 側のソケットに付ける。

姿勢を写す処理は、プラグイン [VRM4U](https://github.com/ruyo/VRM4U) の機能です。自作したのは、この構成と、装備品を付ける位置の扱いです。


## コード

### 2つのメッシュを用意する

[`PlayerCharacter.cpp`](../just_leave_bed/Private/Characters/PlayerCharacter.cpp)

```cpp
// 親のメッシュを非表示にして、アニメーションは常に更新するように設定（親のアニメーションを子に引き継がせるため）
GetMesh()->SetVisibility(false);
GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;

// 子のメッシュを作成して、親のアニメーションを引き継ぐように設定
VisualMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("VisualMesh"));
VisualMesh->SetupAttachment(GetMesh());
```

非表示のメッシュは、既定ではアニメーションの更新が止まります。そのままだと写す元の姿勢が動かないので、常に更新する設定にしています。


### 装備品は見た目の体に付ける

[`EquipHolder.cpp`](../just_leave_bed/Private/Characters/EquipHolder.cpp)

```cpp
// マネキンではなく見た目の体に付ける
USkeletalMeshComponent* VisualMesh = PlayerCharacter->GetVisualMesh();

FName Socket = Item->GetAttachSocket();
if (!VisualMesh->DoesSocketExist(Socket))
{
	return false;
}

NewMeshComp->AttachToComponent(VisualMesh, FAttachmentTransformRules::SnapToTargetIncludingScale, Socket);
```


## こうした理由

- **メッシュを分けた理由**：VRM モデルに直接アニメーションを付けると、モデルごとにアニメーションと IK を作り直すことになります。動きをマネキンに集めれば、見た目は写すだけで済みます。
- **ソケットを VRM 側に作った理由**：マネキンと VRM では骨の長さが違います。マネキン側のソケットに付けると、帽子が頭からずれました。見えている側に付けるのが確実でした。

<!--
📷 **[仮置き] 装備の画像**：帽子をかぶった状態のキャラクター（頭の位置に合っていることが分かるもの）。
置き場所：`docs/images/03-equip.png`
-->
<!-- ![装備した状態](images/03-equip.png) -->


## 足すときの手順

- **見た目の差し替え**：VRM モデルを読み込み、`VisualMesh` に設定する。装備用のソケットを同じ名前で作る。C++ の変更は不要。
- **アニメーションの追加**：マネキン用にリターゲットし、マネキン側に足す。VRM 側は触らない。
