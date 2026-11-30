# X-Wolves

DirectX11 + PhysX 4.1 で作った、Unity風(GameObject + Component)のC++ゲームエンジンです。2D(スプライト)と3D(メッシュ・FBXモデル)の両方に対応しています。

このリポジトリは、学生チームで開発している `3D_FreamWork` のうち、**Engine(フレームワーク本体)**を取り出して、その上でチームのゲーム **「どこだ！」(`dokoda` プロジェクト)** を作っているものです。元のリポジトリのサンプルゲーム(Sample2D / Sample3D)やデモは含まれていません。

---

## Engineでできること

`GameObject` は中身のない入れ物で、`Component`(部品)を `AddComponent<T>()` で付けて見た目や動きを作ります(継承ではなく組み合わせ)。Engineは機能ごとにフォルダが分かれています。

| フォルダ | 主な内容 |
|---|---|
| `Core` | ゲームの起動(GameEngine)、Scene / SceneManager、GameObject / Component / Transform、Input、Time / Timer、EventBus、ObjectPool、Resources、数学関数(MathUtil) |
| `Render` | 2D描画。SpriteRenderer、Camera、CameraFollowComponent、CameraShake、画面エフェクト(ScreenEffect)、パーティクル(ParticleRenderer)、Texture / Image など |
| `Render3D` | 3D描画。MeshRenderer、FBXモデル(Model / ModelRenderer / SkinMesh)、地形(Terrain)、水面(WaterRenderer)、ライト、影、マテリアル、LOD、描画カウンタ |
| `Physics` | PhysXによる物理演算。RigidbodyComponent、Collider、衝突の通知 |
| `Audio` | BGM / SEの再生、AudioSourceComponent、AudioListenerComponent |
| `UI` | 文字(Text / TextRenderer)、ゲージ、スライダー、ボタン、Anchor |
| `Animation` | イージング(Ease)、TweenComponent、スプライト / モデルのアニメーション |
| `Transition` | シーン切り替えの演出(フェード、スプライトを使った切り替え) |
| `Behavior` | 移動・追いかけ・ホーミング・視界判定(VisionComponent)・経路探索(NavGrid / PathFollowComponent) |
| `Data` | CSVの読み込み(Csv)、セーブデータ(SaveData) |
| `ThirdParty`(Engine内) | WICTextureLoader11(画像読み込み) |

使い方の細かい説明(各機能のサンプルコードなど)は、元のリポジトリ `3D_FreamWork` の README にあります。

`Mesh::CreateCapsule` のように実際の大きさで作った形は、`meshRenderer->SetIgnoreScale(true)` にすると `transform.scale`(親の分も含む)で引き伸ばさずに描けます(位置と回転は反映します)。`transform.scale` を当たり判定の大きさに使いながら、見た目を二重に拡大しないための設定です。

---

## ゲーム(dokoda)

作っている途中のゲームです。起動するとタイトル画面が出て、`Start` ボタンを押すとロビー画面に切り替わります。ロビーから、LAN通信で複数人、または1人でゲーム画面に入ります。

ゲーム画面には、100×100の地面があります。1人で遊ぶ時は、5色・計10体のNPCもいます(通信で遊ぶ時は、NPCはまだ出ません)。NPCは待機と移動をくり返し、移動する時は経路探索(NavGrid / PathFollowComponent)を使います。画面は暗くしてあり、黄色のスポットライトが1つ置いてあります。当たり判定のデバッグ表示は有効になっています。

ゲームシーンの明るさは、`dokoda\GameScene.cpp` の `NIGHT_LIGHT_COLOR` と `NIGHT_AMBIENT_COLOR` で調整します。

### ロビーの操作

| キー | できること | 使える時 |
|---|---|---|
| `H` | ホストになる(自分はプレイヤー0) | つないでいない時 |
| `F` | LANのホストを探して、最初に見つかったホストに参加する | つないでいない時 |
| `J` | 127.0.0.1(同じPC)のホストに参加する | つないでいない時 |
| `P` | 1人で遊ぶ(通信なし) | つないでいない時 |
| `O` | 1人で遊ぶ時の役(鬼 / 逃走者)を切り替える。最初は鬼 | つないでいない時 |
| `←` `→` | 鬼にするプレイヤーを選ぶ(選んだ番号は参加者の画面にも出ます) | ホスト |
| `Enter` | ゲーム開始(2人以上いる時) | ホスト |
| `X` | 抜ける / 部屋を閉じる / 探すのをやめる | いつでも |
| `Esc` | 抜けてタイトルへ戻る | いつでも |

1人で遊ぶ時に鬼を選ぶと、空中からの一人称視点になります(逃走者は体だけ置かれ、操作できません)。逃走者を選ぶと、後ろから見る三人称視点になります。

開始に必要な人数は `dokoda\Match.h` の `MIN_PLAYERS`(テスト用に2。4人にする時はここを直します)で、最大は4人です。

### 通信で遊ぶ手順

**1台のPCで試す**

1. `dokoda.exe` を2つ起動する(Visual Studioからデバッグ実行している時は、もう1つは出力フォルダ `3D_FreamWork\x64\Debug\` の `dokoda.exe` をそのフォルダで起動する)
2. 両方で `Start` を押してロビーへ
3. 片方で `H`(ホスト)、もう片方で `J`(参加)
4. ホストが `←` `→` で鬼を選び、`Enter` で開始

操作できるのは選んでいる(手前にある)ウィンドウだけです。別のウィンドウを選ぶとカーソルの固定が外れ、ウィンドウの中を左クリックすると固定し直します。

**別々のPCで遊ぶ**

1. 全員が同じLANにつなぎ、同じ版のゲームを起動する
2. 1人が `H`、ほかの人は `F`。初めての起動でWindowsのファイアウォールの確認が出たら、プライベートネットワークを許可する
3. `F` で見つからない場合は、ファイアウォールやネットワークの設定を確認してください(IPアドレスを手で入力して参加する機能は、まだありません)

同じLANの信頼できる相手と遊ぶ前提です(暗号化や認証はありません)。ゲームはUDPの47200番(ホスト探索は47201番)を使います。

**ゲーム中**

- `Esc` を押すと抜けてロビーに戻ります。ホストが抜けると、全員がロビーに戻ります
- 参加している人が抜けると、その人の鬼 / 逃走者は消えます(鬼の人が抜けても、ゲームは鬼がいないまま続きます)
- ゲームの途中で参加した人は、逃走者になります

**通信の仕組み(コードを直す時)**

- ルールと移動の計算はホストだけがします。ほかの人は入力(移動・向き・ボタン・ホイール)だけをホストに送り、ホストから届いた位置を表示します
- 入力を集める役(`PlayerInputController` / `OniInputController`)は自分が操作する物にだけ付けます。動かす役(`PlayerController` / `OniController`)は、最初に `HasAuthority()` を調べてホスト(と1人で遊ぶ時)だけ動きます。動かす役の中でキー入力を直接読まないでください
- カメラの向きは各自のPCですぐに動きます。鬼が操作できない状態は、ホストが共有の値 `OniStunned` で知らせます
- 入力の詰め方は `dokoda\MatchInput.h`、シーンやプレハブの番号は `dokoda\Match.h` にあります
- 同期しているのは、鬼と逃走者の位置、ライトの向き、ミッションの状態(未着手 / 進行中 / クリア)、残り時間・達成数・勝敗、鬼が操作できない残り秒数です。NPCはまだ同期していません。ミッションの途中の秒数や回数も送りません
- 画面表示(`MatchHudController`)は各PCで作ります。ホストが知らせた共有の値を読んで表示します

### ミッション

`Assets\Data\Missions.csv` の1行につき1つ、地面に円盤(ミッション地点)が出ます。円盤は、ホスト(と1人で遊ぶ時)の `MissionManager` が `Network::Spawn` で生成し、全員の画面に出ます(同じ `Id` の行が2つある時は最初の行だけ)。円盤の色で状態が分かります。

| 色 | 状態 |
|---|---|
| 青 | 未着手 |
| オレンジ | 進行中(逃走者がキーを押している、または回数が残っている) |
| 緑 | クリア |

- 今動くのは、キー操作のミッション(`Type` が1)だけです。逃走者が円の中で `KeyID` のキーを `Duration` 秒押し続けると1回になり、`Count` 回でクリアです(離すと秒数は0に戻ります)
- エモート(`Type` が0)とアイテム(`Type` が2)は、仕組みがまだ無いのでクリアできません
- `Id` は0〜9にしてください。位置(`PosX` / `PosZ`)は仮の値です。CSVを直したら、ビルドし直すと出力フォルダにコピーされます。位置はホストのCSV、半径・キー・名前は各PCのCSVを使うので、全員が同じCSVを使ってください

### ライト

逃走者がライトの近く(水平の距離が5以内。仮の値で、`dokoda\LightController.h` の `CONTROL_RADIUS`)にいる時だけ、`Shift` + 矢印キーで向きを変えられます。鬼は変えられません。ライトは地面の中央から少し手前(X=0、Z=-3)の上にあります。

### 画面表示

| 表示 | 見える人 |
|---|---|
| 残り時間、ミッション達成数 | 全員 |
| 「Eキーで〜」の案内 | ミッションの円の中にいる逃走者本人 |
| 動けない残り秒数 | 鬼本人 |
| ゲーム終了の1行(結果画面はまだありません) | 全員 |

### 操作

| 操作 | 鬼 | プレイヤー |
|---|---|---|
| マウス移動 | 視点を回す | カメラを回す |
| `W` `A` `S` `D` | 向いている方向を基準に水平移動 | カメラの向きを基準に移動 |
| `E` / `Q` | 上昇 / 下降 | なし |
| マウスホイール | 奥に回すと視線の方向へ進み、手前に回すと下がる(ホイールで動く高さは8〜30) | なし |
| `Shift` + 矢印キー | なし | ライトの近くにいる時、向きを変える |
| ミッションのキー(今のCSVでは `E`) | なし | ミッションの円の中で押し続ける |
| 左クリック | 画面中央がNPCなら5秒間操作できなくなる。カーソルの固定が解除された時は固定し直す | カーソルの固定が解除された時に、固定し直す |
| `Esc` | 抜けてロビーへ | 同じ |

ゲーム中はカーソルが隠れて画面の中央に固定されます。別のウィンドウを選ぶと解除されます。

### まだできていないこと

- 結果画面(`GameManager` に制限時間5分と勝敗の判定はあり、画面には1行だけ出ます)。逃走者と鬼の人数は、実際の人数と合っていません(3人と1人の固定)
- 鬼がプレイヤーを捕まえる処理(画面の中央に映っている物を調べる `OniController::GetLookTarget` はあります)
- エモート・アイテムのミッション、ミッションの抽選
- ユニークNPC・ギミックをゲーム画面に置くこと
- NPCの移動先が建物と重なっていないかの判定

---

## フォルダ構成

```
X-Wolves\
├── 3D_FreamWork\
│   ├── 3D_FreamWork.sln     Engineとdokodaを含むソリューション
│   ├── PhysX.props          PhysXのinclude / lib設定をまとめたプロパティシート
│   ├── Shader.hlsl          2D用シェーダー
│   ├── Shader3D.hlsl        3D用シェーダー
│   ├── Shader3DSkin.hlsl    骨で曲げるFBX用シェーダー
│   ├── Shader3DCommon.hlsli 3Dシェーダー共通の計算
│   ├── Shader3DWater.hlsl   水面用シェーダー
│   ├── Assets\              画像・音声・モデルなどを置く場所(ボタン画像と Data\Missions.csv)
│   ├── Engine\              エンジン本体(静的ライブラリ。Engine.vcxproj)
│   └── dokoda\              ゲーム「どこだ！」(dokoda.vcxproj)
├── ThirdParty\
│   ├── PhysX\               PhysX 4.1(ビルド済みのinclude / lib / dll)
│   └── ufbx\                FBX読み込みライブラリ
└── .gitignore
```

- `Assets\` は、ビルド時にEngineが出力フォルダへコピーする素材置き場です。ゲームで使う素材はここに入れます。
- `ThirdParty\` は `3D_FreamWork\` の1つ上にあります。`PhysX.props` と `Engine.vcxproj` がこの位置を前提にしているので、フォルダの位置を動かさないでください。

---

## ビルド方法

必要なもの: Windows、Visual Studio 2022(「C++によるデスクトップ開発」ワークロード)。

1. `3D_FreamWork\3D_FreamWork.sln` をVisual Studioで開く
2. 構成を `Debug` または `Release`、プラットフォームを **x64** にする(x64のみ対応)
3. 「ビルド」→「ソリューションのビルド」

できあがるもの: `3D_FreamWork\x64\Debug\` の `Engine.lib` と `dokoda.exe`(Releaseなら `x64\Release\`)。ビルド時にPhysXのDLL・シェーダー・`Assets\` も同じ出力フォルダへコピーされます。これらのビルド成果物はGitには含めません(`.gitignore`で除外)。

別のゲームからEngineを使う時は、ゲーム用のプロジェクトを同じソリューションに追加し、`Engine.vcxproj` への `ProjectReference` と `PhysX.props` のImportを設定してください。

---

## 元のリポジトリについて

このエンジンは、学生チームの `3D_FreamWork` から切り出したものです。

## ライセンスについて

- PhysX 4.1(NVIDIA)は `ThirdParty\PhysX\` に入っています。BSD 3-Clause型のライセンスで、条文は `ThirdParty\PhysX\LICENSE.txt` にあります。
- ufbx は `ThirdParty\ufbx\` に入っています。条文は同じフォルダの `LICENSE` にあります。
- このリポジトリ自体のライセンスは、まだ決めていません。
