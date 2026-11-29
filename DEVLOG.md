# アフレコ録音 開発メモ

AviUtl ExEdit2 用の汎用プラグイン。録音開始と同時にプレビュー再生し、停止すると録音した音声を開始位置に配置する。

- 配置先: `C:\ProgramData\aviutl2\Plugin\afreco_rec.aux2`
- メニュー: 編集 > アフレコ録音 > 録音 開始／停止（再生連動） / 保存先フォルダを選ぶ / 保存先フォルダを開く
- 録音: waveIn (Windows 既定の録音デバイス)、モノラル 16bit、シーンのサンプリングレート
- 再生の開始・停止: SDK に再生 API が無いためスペースキーを SendInput で送る
- 再生状態は get_edit_state() を 15ms ごとに確認。再生が止まったら録音も終了
- 録音開始〜再生開始の頭の余白は WAV から切り詰める
- 設定: プラグインと同じ場所の `afreco_rec.ini` ([config] dir=保存先)
- SDK: plugin2.h (https://github.com/aviutl2/aviutl2_sdk_mirror) の構造体を必要部分だけ手書きで定義
- ビルド: `build.sh` (CRT 不使用の freestanding。clang++ / lld-link / llvm-dlltool)

## エフェクト自動付与 (v0.2)
- 録音して配置した音声オブジェクトに、Utsbox の「イコライザー」「コンプレッサー」を自動で付ける
- メニュー: エフェクト設定（イコライザーなど） / 選択中のオブジェクトに今の設定を付ける
- 設定ウィンドウは GDI の自前描画。EQ は 8 バンド (100〜12800Hz, ±15dB) の点をドラッグ、コンプレッサーはスライダー
- Utsbox の項目名と範囲は .auf2 の FILTER_ITEM_TRACK から読み取った値
  - イコライザー: 100Hz,200Hz,...,12800Hz (各 -15〜15, 0.1刻み)
  - コンプレッサー: 原音(0〜3000,既定100) 音量(圧縮後)(0〜1000,100) 閾値(Threshold)(0.01〜1,0.5) 圧縮比率(Ratio)(1〜20,1) 閾値調整(1〜100,10)
- EDIT_SECTION の find_effect(50) / set_effect_item_value(58) / create_effect(64) を番号で呼んでいる
- 設定は afreco_rec.ini の [effect]

## 状態
- v0.1: 録音・再生連動・配置は実機で動作確認済み
- v0.2: 設定画面とエフェクト付与を追加
- v0.3: 遅れ補正 (ms) を追加。[config] offset_ms。録音の頭をそのぶん余分に詰める
- v0.4: 「録音ファイルが無音」報告への対応。マイク選択 ([config] mic=デバイス名、空なら WAVE_MAPPER。指定時は WAVE_MAPPED で開く)、
  設定画面のマイクテストと入力メーター、録音中表示に入力メーター、1.5秒入力が無いと警告、録音後ほぼ無音なら警告。
  EQ グラフの高さを 190→140 に縮めて設定画面の高さを据え置き。実機で動作確認済み
- v0.5: 最初・最後の無音カット ([config] trim_head / trim_tail)。10ms ごとのピークで判定、
  しきい値は「最大ピーク/20 (約-26dB)」と「100 (約-50dBFS)」の大きいほう。声の前0.15秒・後0.25秒は残す。
  頭はフレーム単位で切り、そのぶん配置を後ろへずらして映像とのタイミングを保つ
- v0.6: 途中の無音で分ける ([config] split / split_gap_ms 300〜3000, 既定600)。
  gap 以上の無音で区間を分け、区間ごとに rec_..._01.wav, _02.wav ... を書き出して同じレイヤーに並べる (元の 1 本のファイルは削除)。
  分ける場合の余白は 前=min(0.15秒, gap×0.3) / 後=min(0.25秒, gap×0.4)。重なる区間はつなげる。
  判定は compute_segments() (SEG-BEGIN〜SEG-END の純粋な計算) で、合成データのテストで確認済み (segtest.cpp)
- v0.7: 保存先の切り替え ([config] dir_mode 0:共有フォルダ 1:プロジェクトと同じフォルダ)。設定画面の一番上。
  プロジェクトのパスは register_project_load/save_handler と、録音開始時の EDIT_SECTION::get_project_file(12) → PROJECT_FILE::get_project_file_path(5) で取得。
  未保存のプロジェクトなら共有フォルダに保存して知らせる
- v0.8: 字幕 (whisper.cpp) → v0.9 で WhisperAutoSub 連携に置き換え
- v0.9: 字幕は WhisperAutoSub に依存する形。Plugin\whisper_subtitle\whisper_helper.py があるときだけメニューを出す。
  WhisperAutoSub の whisper_subtitle.ini (model/device/backend/language/quality/temperature/morph_split/maxchars/two_line/
  no_prev_text/word_ts/rep_penalty/vad/batched/prompt/hotwords/python/ffmpeg/fw_sp/ow_sp/template/linger/lead/
  remove_punct/remove_exclam/normalize) を読み、同じ形の batch.json を %TEMP% に書いて
  python whisper_helper.py batch.json results.txt を別スレッドで実行。結果 "ci|開始F|終了F|本文" をテキストオブジェクトにする。
  Python・ffmpeg・site-packages の探し方は WhisperAutoSub と同じ順。文字数区切り・2行・句読点削除・全半角・字幕延長・先行表示は
  こちらで同じ設定を当てる (短い字幕の結合は未対応)。字幕は録音の1つ上の空きレイヤー、書式は WhisperAutoSub の書式 .object。
  メニュー: 「録音後の自動字幕 オン／オフ（WhisperAutoSub）」「選択中の音声から字幕を作る（WhisperAutoSub）」
- v1.0: Utsbox (イコライザー/コンプレッサー) が無いときは設定画面のその欄を出さず、画面を詰める
  (EDIT_HANDLE::enum_effect_item(10) で項目名まで確認)。メニュー「選択中のオブジェクトにエフェクトを付ける」は
  Plugin フォルダに Utsbox の .auf2 があるときだけ。設定メニュー名を「設定」に変更。
  結果の読み取り・後処理はテストデータで確認済み
- v1.1: 字幕機能 (WhisperAutoSub 連携) を削除。字幕は WhisperAutoSub 本体で作る。ビルドのみ確認
- v1.2: メニュー「使わなかった録音を削除」。対象は ① プロジェクトと同じフォルダの rec_*.wav、② このプロジェクトで録音した記録が
  残っているファイル (録音ごとに afreco_rec_history.ini の [files] に「wavのパス=プロジェクトのパス」を記録。共有フォルダ保存分用)。
  保存済みの .aup2 (UTF-8) と、今開いているシーンの全オブジェクトのエイリアス (EDIT_SECTION::get_object_alias(5)) に
  ファイル名が出てこないものを「使っていない」と判定。一覧と合計サイズを確認してから SHFileOperationW でごみ箱へ移動 (元に戻せる)。
  プロジェクト未保存・録音中・再生中は実行しない。v1.2 より前に共有フォルダへ保存した録音は記録が無いので対象外
