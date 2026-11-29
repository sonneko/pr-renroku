# 練録 / Renroku 

練録では開発の記録、作業を効率化するためのツールの集合体ソフトです。
WindowsとLinuxで動作します。※１

※コードネームはKirokuです。

## 主な機能
- 機能1：簡単な説明
- 機能2：簡単な説明

## 動作環境・前提条件
- gcc、Meson、Ninja
- GTK 4、SQLite 3

## インストール・セットアップ
    git clone https://github.com/umaidango/seiroku.git
    cd seiroku
    meson setup build
    meson compile -C build
    ./build/kiroku

## ビルド方法

```bash
meson setup build        # 最初に1回だけ（build フォルダに設定を生成）
meson compile -C build   # 書き換えるたびにこれ
./build/kiroku           # 実行
```

具体的な操作手順や設定例があれば記載します。

## フォルダ構成


## 貢献方法（Contributing）
バグ報告や改善提案は Issue または Pull Request でお知らせください。

## ライセンス
このプロジェクトは [MIT License](LICENSE) の下で公開されています。

## 注釈

### ※１
GTK4を使用しており、個人でビルドすれば使用することは可能ですが、開発者である私はMacOSの実行環境を持たないため、成果物はリリースできません。
