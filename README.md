# SS44

SS44は、左右反転して使用できる同一基板とRP2040-Zeroを採用した、44キーの
左右分割キーボードです。左右間はGP29の1線式半二重シリアル通信で接続します。

## ディレクトリ構成

- `ss44_pcb/`: KiCadプロジェクト、回路図、製造データ、3Dモデル、および基板設計で
  使用したシンボル・フットプリントライブラリ
- `firmware/vial-qmk/keyboards/ss44/`: SS44のキーボード定義とVialキーマップ
- `firmware/ss44_vial.uf2`: 左右共通の書き込み済みVial対応ファームウェア

## ハードウェア仕様

片側は4×6のマトリクスで、22キーを実装します。

- 行: GP28、GP27、GP26、GP15
- 列: GP5、GP4、GP3、GP2、GP1、GP0
- ダイオード方向: COL2ROW
- 左右間通信: GP29、RP2040 PIOによる半二重シリアル通信

基板上のジャンパーを適切に短絡した後のTRRS配線は次のとおりです。

- Tip: VCC（5 V）
- Ring 1: データ（GP29）
- Ring 2: 未接続
- Sleeve: GND

USB給電中はTRRSケーブルを抜き差ししないでください。TRRSプラグは挿入途中で
隣接端子を一時的に短絡する可能性があります。

## ファームウェア

[`ss44_vial.uf2`](firmware/ss44_vial.uf2)を左右両方のRP2040-Zeroへ書き込んで
ください。左右判定専用のハードウェア端子がないため、ファームウェアは左手側を
メインとして固定しています。USBは左手側へ接続してください。

再ビルドする場合は、`firmware/vial-qmk/keyboards/ss44`をVial-QMKツリーの
`keyboards/ss44`へコピーまたはシンボリックリンクし、次を実行します。

```sh
qmk compile -kb ss44 -km vial
```

以前の動的キーマップがEEPROMに残っている場合は、左手側の最上段・最外側キーを
押しながらUSBを接続して初期化してください。Vialからアンロックを求められた場合は、
左右の最上段・最外側キーを同時に押してください。

Tap/Holdキーの判定時間（`TAPPING_TERM`）の初期値は300msです。Vialの
「QMK Settings」で変更した値はEEPROMへ保存されるため、新しい初期値を反映するには
Bootmagicによる初期化、またはVial上での設定リセットが必要です。

## 基板データ

メインのKiCadプロジェクトは`ss44_pcb/ss44/ss44.kicad_pro`です。
`ss44_pcb/_Library.*`、`ss44_pcb/KiCAD_FootPrint`、
`ss44_pcb/isw-kbd-lib`には、基板設計で参照したライブラリが入っています。
