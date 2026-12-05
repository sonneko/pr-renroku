---
title: 練録（Renroku）— 開発のお供、そして相棒。
lang: ja
---

<img class="hero" src="img/splash-ja.svg" alt="練録（Renroku）— 開発のお供、そして相棒。">

# 練録（Renroku）

**開発のお供、そして相棒。**

AIがコードを書く時代に、あえて自分でコードを書きたい人のための開発アプリです。ローカル記録帳を土台に、開発の道具箱として育てていきます。

[GitHub リポジトリを見る](https://github.com/umaidango/renroku){.button}

![練録の画面イメージ（日本語）](https://raw.githubusercontent.com/umaidango/renroku/main/docs/images/ui-ja.png)

※ コンセプトモックアップです。まだ実装されていない画面も含みます。

## ミッション

1. **AI Slop を食い止めること**
2. **革新的な技術を生み出す開発者を増やすこと**
3. **選択肢を減らさないこと**

## 姿勢：人間が書き、AIは相棒

- コードは人間が書きます。AIは雑用と助言だけを引き受けます
- 将来搭載予定の Computer Use（画面認識＋自動操作）も、「代わりに書くため」ではなく「雑用を片付けて、書く時間を増やすため」のものです
- エージェントのカーソルは緑＋「Agent」タグ、ユーザーはグレー。**誰が操作しているかが常に見える**設計にします

<div class="cursors">
<figure>
<img src="img/cursor-agent.svg" alt="エージェントのカーソル（緑＋Agentタグ）">
<figcaption>エージェントのカーソル（緑＋「Agent」タグ）</figcaption>
</figure>
<figure>
<img src="img/cursor-user.svg" alt="ユーザーのカーソル（グレー）">
<figcaption>ユーザーのカーソル（グレー）</figcaption>
</figure>
</div>

## キャラクター

<section class="characters">
<div class="char-grid">
<div class="char-card">
<img class="char-face" src="img/sparklin.svg" alt="スパークリン">
<img class="char-name" src="img/name-sparklin.svg" alt="スパークリン">
</div>
<div class="char-card">
<img class="char-face" src="img/char-munieru.svg" alt="ムニエル">
<img class="char-name" src="img/name-munieru.svg" alt="ムニエル">
</div>
<div class="char-card">
<img class="char-face" src="img/char-lucas.svg" alt="ルーカス">
<img class="char-name" src="img/name-lucas.svg" alt="ルーカス">
</div>
</div>
</section>

## 画面構成

- **ホーム** — 記録の入口
- **時計** — 集中タイマー（次の実装対象）
- **記録** — 記録の中身（器を先に用意し、中身はこれから）
- **設定** — アプリの設定

## 技術スタック

- 言語：C
- UI：GTK 4（画面は Cambalache で作った `.ui` を GtkBuilder で読み込み）
- 保存：SQLite
- ビルド：Meson + Ninja
- 対応 OS：Windows / Linux

## 現在の状態

> 開発初期（alpha前）です。ウィンドウ表示とサイドバーでのページ切り替えまで実装済みで、次は時計（集中タイマー）を作ります。

## リンク

- [リリース](releases.html) — GitHub Releases の一覧
- [ドキュメント](docs.html) — 設計書・記録のひな型など
- [GitHub リポジトリ](https://github.com/umaidango/renroku) — ソースコードはこちら
