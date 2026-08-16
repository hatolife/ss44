# SS44 引継ぎ・運用ガイド

このファイルは、このリポジトリを保守する担当者・エージェント向けの作業手順です。
記載内容は 2026-08-16 時点のローカル環境と Git 履歴を調査した結果に基づきます。

## リポジトリの役割

SS44 は、同一の左右反転基板を2枚使う44キー分割キーボードです。このリポジトリでは
KiCadの基板設計、Vial-QMK用のキーボード定義、配布用UF2をまとめて管理しています。

- `ss44_pcb/`: KiCadプロジェクト、製造データ、3Dモデル、参照ライブラリ
- `firmware/vial-qmk/keyboards/ss44/`: ファームウェア定義の正本
- `firmware/vial-qmk/keyboards/ss44/keymaps/vial/keymap.c`: 通常変更するVialキーマップ
- `firmware/ss44_vial.uf2`: 配布・書き込み用成果物。Gitで追跡する
- `vial-qmk/`: ローカルのVial-QMKチェックアウト。`.gitignore`対象であり、製品ソースの正本ではない
- `build.sh`: ローカルVial-QMKを使ってビルドし、UF2を所定位置へコピーするスクリプト

## 最重要: 正本とビルドツリーは自動同期されない

編集対象の正本は `firmware/vial-qmk/keyboards/ss44/` です。一方、`./build.sh` が実際に
コンパイルするのは、既定では `vial-qmk/keyboards/ss44/` です。`build.sh` は両者をコピー・
同期しません。正本だけを編集してビルドすると、古いソースからUF2が生成される可能性が
あります。

ファームウェア変更時は次の順序を守ってください。

1. `firmware/vial-qmk/keyboards/ss44/` を編集する。
2. 正本をビルド用Vial-QMKの `keyboards/ss44/` へコピーするか、同ディレクトリを正本への
   シンボリックリンクにする。
3. `diff -qr firmware/vial-qmk/keyboards/ss44 vial-qmk/keyboards/ss44` で意図しない差分が
   ないことを確認する。Windows由来の `Zone.Identifier` はビルド対象ではない。
4. `./build.sh` を実行する。
5. キーマップ等のソースと、生成された `firmware/ss44_vial.uf2` を同じ変更単位でコミットする。

外部のVial-QMKツリーを使う場合は次のように指定します。

```sh
VIAL_QMK_DIR=/path/to/vial-qmk ./build.sh
```

`VIAL_QMK_DIR`を使う場合も、そのツリーの `keyboards/ss44/` を先に正本と同期してください。

## ビルド環境と確認済み状態

調査時にビルド成功を確認した環境は次のとおりです。

- Vial-QMK: `vial` ブランチ、commit `dd43959a`
- QMK CLI: 1.2.0
- ARM GCC: `arm-none-eabi-gcc` 14.2.1
- ビルド対象: `ss44:vial`
- 出力元: `vial-qmk/.build/ss44_vial.uf2`
- 最終出力: `firmware/ss44_vial.uf2`

ビルドコマンドはリポジトリルートで次を実行します。

```sh
./build.sh
```

ローカルのQMK設定 `user.keyboard=sss46` が無効なため、開始時に
`ValueError: Invalid keyboard: sss46` と表示されることがあります。調査時はその後
`Making ss44 with keymap vial` へ進み、リンクとUF2生成に成功しているため、この警告自体は
SS44のビルド失敗ではありません。最終的な終了コードと `Firmware written to ...` を確認して
ください。

ビルド後の最低限の確認:

```sh
git status --short
git diff --stat
git diff -- firmware/vial-qmk/keyboards/ss44/keymaps/vial/keymap.c
```

UF2はバイナリなので通常のdiffでは内容を確認できません。ビルド成功、更新時刻、ファイル
サイズ、および正本とビルドツリーの一致を組み合わせて確認してください。

## ファームウェア仕様

- MCU / bootloader: RP2040 / RP2040 bootloader
- レイアウト: `LAYOUT_split_3x6_4`
- マトリクス: 片側4行×6列、片側22キー
- 行ピン: GP28, GP27, GP26, GP15
- 列ピン: GP5, GP4, GP3, GP2, GP1, GP0
- ダイオード方向: COL2ROW
- 左右通信: GP29、RP2040 PIOの `vendor` 半二重シリアル
- 左右判定: `MASTER_LEFT` 固定。USBは左手側へ接続する
- デバウンス: `DEBOUNCE 50` と `DEBOUNCE_TYPE = sym_eager_pk`
- Vial動的レイヤー数: 5
- `TAPPING_TERM`: 300 ms
- Bootmagic: 左手側の最上段・最外側キー
- Vial unlock: 左右の最上段・最外側キーを同時押し

キーマップのレイヤー番号は `keymap.c` のenum順です。

0. `_BASE`
1. `_LOWER`
2. `_RAISE`
3. `_NUMPAD`
4. `_EXTRA`

日本語配列用記号は `keymap_japanese.h` の `JP_*` キーコードを優先してください。たとえば
`~` は `JP_TILD`、`^` は `JP_CIRC` です。

## 書き込みと実機運用

`firmware/ss44_vial.uf2` は左右共通です。同じUF2を左右両方のRP2040-Zeroへ書き込み、通常は
左手側へUSBを接続します。

デフォルトキーマップや `TAPPING_TERM` を変更しても、以前のVial設定がEEPROMに残っていると
実機へ反映されません。左手側の最上段・最外側キーを押しながらUSB接続してBootmagic初期化を
行うか、Vial側で設定をリセットしてください。

ブートローダーへ入る方法:

- RP2040-Zeroのリセットボタンをダブルタップする
- 左手側の最上段・最外側キーを押しながらUSB接続する
- キーマップ上の `QK_BOOT` を使う

USB給電中にTRRSケーブルを抜き差ししないでください。挿抜途中の端子短絡により故障する
可能性があります。

## Git運用

ファームウェア変更のコミットには、原則として次の2点を含めます。

- `firmware/vial-qmk/keyboards/ss44/` 配下の変更ソース
- そのソースから再ビルドした `firmware/ss44_vial.uf2`

ローカルの `vial-qmk/` は無視対象なのでコミットしません。作業ツリーには別作業の変更が
残ることがあるため、`git add` は対象パスを明示し、無関係な変更を混ぜないでください。

本資料の作成時点では、次の既存の未コミット変更が存在します。

- `README.md`: `build.sh` を使う再ビルド手順への更新
- `firmware/vial-qmk/keyboards/ss44/config.h`: `DEBOUNCE 50` の追加
- `firmware/vial-qmk/keyboards/ss44/keymaps/vial/rules.mk`: 空行を含む変更
- `build.sh`: 未追跡のビルドスクリプト

これらは既存作業として保持し、別の依頼で明示されない限り、破棄・巻き戻し・無関係な
コミットへの混入をしないでください。作業開始時と終了時には必ず `git status --short` を
確認してください。

## 基板データを変更する場合

メインプロジェクトは `ss44_pcb/ss44/ss44.kicad_pro` です。製造用ZIP、BOM、座標、回路図、
トップ・ボトム基板、3Dモデルも同じツリーに含まれます。生成物が多いため、KiCad変更時は
設計ソースと製造出力のどちらを更新したかをコミット説明に明記し、ファームウェア変更とは
可能な限り分離してください。
