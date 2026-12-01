# SS44 KeyCore preview

KeyCoreを外部プロジェクトとして利用するホスト試作。従来のVial-QMKソース・UF2・基板は変更しない。このディレクトリはまだ実機向けファームウェアを生成しない。

KeyCore参照版: c9d37380d0109205d0fe12721d901e0dd9193f8d。別途取得してKEYCORE_ROOTで指定する。

```sh
cmake -S firmware/keycore -B build/keycore-host -G Ninja -DKEYCORE_ROOT=/path/to/keycore
cmake --build build/keycore-host
ctest --test-dir build/keycore-host --output-on-failure
```

左はキーID0–21、右は22–43。各4行6列、親指行col4/5は不在。Vialの8行行優先インポート順と一致する。GPIOは既存keyboard.jsonに基づく。ボードID 0x53533434 は暫定。物理GPIO走査、GP29半二重PIO、左/右のファームウェアの起動方式、FIDOとのARMビルド統合は未実装。

Pico試作のGP5設定許可はSS44では列GPIOと衝突するため流用しない。認証承認候補は左の物理BOOTSEL。設定許可はローカル物理入力で別途設計する。遠隔キーから認証操作を生成しない。TRRSの通電中挿抜は禁止。

ホスト試験: GCC C++14、ASan/UBSan、CTest 1/1 PASS。右キーが左のLayer-Tapを確定、レイヤー解放後もキー解放先保持、通信断で解除、欠損セル除外を検証。試験用キーマップのみ使用し、個人のVial設定はコミットしない。

KeyCore側チケット: https://github.com/hatolife/keycore/blob/main/issue/0019-ss44-consumer.md
