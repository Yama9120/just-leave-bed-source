# 05. 段差でのガクつき解消

[← README に戻る](../README.md)

段差を上り下りするとき、カメラとキャラクターが1フレームで跳ねる問題を解消しました。

<!--
📷 **[仮置き] 修正前・修正後の動画**：階段か段差を上り下りする場面を、修正前と修正後で1本ずつ（各5〜10秒）。一番違いが伝わるので、できれば入れたい。
置き場所：YouTube（限定公開）の URL を貼る。または `docs/images/05-before.gif` `05-after.gif`
-->
<!--
| 修正前 | 修正後 |
|---|---|
| ![](images/05-before.gif) | ![](images/05-after.gif) |
-->


## やりたかったこと

段差でも、カメラとキャラクターをなめらかに見せたい。


## 原因

キャラクターの当たり判定（カプセル）は、段差を上るとき、1フレームで上へ瞬間移動します（ステップアップ）。カメラもメッシュもカプセルに付いているので、一緒に跳ねます。

補間は連続した変化をなめらかにする処理なので、1フレームで起きる不連続な変化には効きません。


## 仕組み

カメラは、SpringArm のカメララグでなめらかにしました。メッシュは、次の処理を自作しています。

1. 毎フレーム、前フレームからの高さの変化を測る。
2. 「普通に移動して出せる速さ」で説明できる分を引く。
3. 残った分を、段差による瞬間移動とみなす。
4. その分だけメッシュを逆向きにずらし、見た目を据え置く。
5. ずらした量を、毎フレーム少しずつ 0 に戻す。

<!--
📷 **[仮置き] 図**：横軸が時間、縦軸が高さのグラフ。「カプセルの高さ（階段状に跳ねる）」と「メッシュの高さ（なめらかに追いつく）」の2本の線。手書きの図でもよい。
置き場所：`docs/images/05-graph.png`
-->
<!-- ![カプセルとメッシュの高さ](images/05-graph.png) -->


## コード

[`PlayerCharacter.cpp`](../just_leave_bed/Private/Characters/PlayerCharacter.cpp)

```cpp
void APlayerCharacter::UpdateMeshStepSmoothing(float DeltaTime)
{
	// 前フレームからのカプセルのZ座標の変化量を計算する
	const float CurrentActorZ = GetActorLocation().Z;
	const float DeltaZ = CurrentActorZ - PreviousActorZ;
	PreviousActorZ = CurrentActorZ;

	// 「通常の移動」として説明できる1フレームあたりのZ変化量の上限
	const float MaxExplainableDelta = MaxSmoothVerticalSpeed * DeltaTime;

	// 上限を超えた分（例：段差乗り越えによる瞬間移動の成分）だけを取り出す
	const float SnapDelta = DeltaZ - FMath::Clamp(DeltaZ, -MaxExplainableDelta, MaxExplainableDelta);

	const float PreviousOffset = MeshStepZOffset;

	// 段差の影響でメッシュが上下する量を滑らかに補間する
	MeshStepZOffset = FMath::FInterpTo(MeshStepZOffset - SnapDelta, 0.f, DeltaTime, MeshStepInterpSpeed);

	// メッシュのZ座標を補間後の段差の影響量に応じて上下させる
	GetMesh()->AddRelativeLocation(FVector(0.f, 0.f, MeshStepZOffset - PreviousOffset));
}
```


## ぶつかった壁

### ① 段差を往復するたびに、キャラクターが浮いていく

- **原因**：打ち消した量を変数に記録していましたが、メッシュの位置への反映が合っておらず、ずれが少しずつ溜まっていました。
- **解決**：メッシュを「今回の補正 − 前回の補正」の差分だけ動かす形にしました（上のコードの最後の行）。補正が 0 に戻れば、メッシュも必ず元の位置に戻ります。


### ② 坂道や不整地でも、メッシュがずれる

- **原因**：高さの変化には、「段差による瞬間移動」と「床に沿ったなめらかな変化」の2種類があります。全部を打ち消すと、坂を歩くだけでメッシュが地面から遅れます。
- **解決**：通常の移動で説明できる範囲（`MaxSmoothVerticalSpeed × DeltaTime`）を超えた分だけを打ち消すようにしました。

どちらも、推測で数値を変えるのではなく、高さの変化量とずらした量を画面に出して、どのフレームで何が起きているかを確かめてから直しました。


## 関連する記事

同じ「1フレームの不連続な変化を打ち消してから補間する」考え方で、しゃがみ時のカメラも直しています。坂道での Foot IK の揺れは、Control Rig 側の補間で直しました。

- [【UE5/C++】しゃがみに連動してカメラを滑らかに下げる - Smooth Crouch Camera -](https://qiita.com/80ryu/items/27aa8c02e4e08dbcb97c)
- [【UE5】サンプルのFoot IKが坂道でカクつくことを防ぐ - Fix Foot IK Jitter on Slopes -](https://qiita.com/80ryu/items/63de7f5e2acc13535ab6)
