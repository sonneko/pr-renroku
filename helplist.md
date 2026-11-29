# 精録 / Seiroku ヘルプリスト

困ったときに見る早見表。コード本体はうまだん、雑用とこの手の文書は Muse 担当。

- リポジトリ: https://github.com/umaidango/seiroku （public / main のみ）
- ローカル: WSL2 Ubuntu の `~/kiroku`
- 正式名: 精録 / Seiroku（srk.ds1.jp）、コードネーム: kiroku

## 起動コマンド

```bash
# Cambalache（X11方式。alias設定済み）
GDK_BACKEND=x11 GALLIUM_DRIVER=d3d12 /usr/bin/cambalache
# バージョンは 1.2.0-1（26.10向け .deb を直接入れたもの。apt の候補は1.0のまま）

# VS Code は必ず WSL 側から開く（\\wsl.localhost で直接開くと git がバグる）
cd ~/kiroku && code .
```

## ビルドと実行

```bash
meson setup build        # 最初に1回だけ
meson compile -C build   # 書き換えるたび
./build/kiroku           # 実行（プロジェクト直下で叩く。相対パス前提）
```

## git の基本ループ

```bash
git status               # 変更の確認
git add .
git commit -m "内容"
git push
git log --oneline        # 履歴
git restore ファイル名    # 変更を取り消す
```

## ID・ページ名 一覧（kiroku.ui）

| 対象 | ID / 名前 |
|---|---|
| メインウィンドウ | `main_window` |
| GtkStack | `main_stack` |
| ホームボタン | `btn_home` |
| 時計ボタン | `btn_clock` |
| 記録ボタン | `btn_records` |
| 設定ボタン | `btn_settings` |
| ページ名（StackPage） | `home` / `clock` / `records` / `settings` |

ページ移動は `gtk_stack_set_visible_child_name(stack, "clock")` の形。

## GTK 配線の型（main.c）

- `.ui` 読み込みは `gtk_builder_add_from_file()`、失敗時は `GError` で理由が出る
- 部品の取得は `gtk_builder_get_object(builder, "ID")`
- CSS は起動時に1回だけ：`GtkCssProvider` に `css/style.css` を読ませて display に登録。効いてるか不安なら `window { background: red; }` の真っ赤テストで切り分け
- メインループは gtk_init 流なら「窓が全部閉じるまで `g_main_context_iteration` を回す」形
- `g_object_unref(builder)` は builder の片付け（参照カウントを減らして0なら解放）。アプリ終了そのものではない

## 言葉メモ

- `argc` / `argv`：起動時に渡されるコマンドライン引数の個数と文字列配列。`gtk_init(&argc, &argv)` にポインタで渡すのは、GTK が自分の分の引数を抜き取るため
- `bool` は `<stdbool.h>`、GTK の真偽は `gboolean`（`TRUE`/`FALSE`）。`<gboolean.h>` というファイルは無い
- 非同期＝「待たずに、終わったら知らせてもらう」書き方（1スレッドでも可）。マルチスレッド＝本当に複数スレッドで同時実行。別物
- 時計のような定期処理は `g_timeout_add_seconds(1, ...)`（メインループ側）。画面に触れるのはメインスレッドだけ
- 重い処理だけ裏スレッド＋ `g_idle_add()` で結果を戻す

## Cambalache のハマりどころ

- GtkStackPage の中身は **child プロパティ** で入れる。直接 `<child>` を足すと GtkBuilder がエラーで落ちる
- スタイル欄に空のクラス行を残すと、名前なし `<class/>` が保存されてプレビューが壊れる。空行は消す
- プレースホルダの増減はプロパティではなくショートカット：**Ctrl+Insert** で追加、**Ctrl+Delete** で削除
- ラベルの文字揃えは `xalign`（0=左 / 0.5=中央 / 1=右）、部品自体の寄せは `halign`
- 文字サイズはプロパティに無い。CSS クラス（組み込みの `title-1`〜`caption` 等）で変える

## 日本語入力（WSL）

- 正解は **fcitx（4）+ fcitx-mozc**。IBus と Fcitx5 は WSLg では動かなかった
- アプリ起動時に `GTK_IM_MODULE=fcitx XMODIFIERS=@im=fcitx`、切替は Ctrl+Space
- 表示の日本語は fonts-noto-cjk で解決済み
