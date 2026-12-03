---
title: Renroku — A companion for development
lang: en
---

<img class="hero" src="../img/splash-en.svg" alt="Renroku — A companion for development">

# Renroku

**A companion for development.**

Renroku is a development app for people who still want to write code themselves in an age when AI writes it for them. It starts as a local record book and grows into a toolbox for development.

[View the GitHub repository](https://github.com/umaidango/renroku){.button}

![Renroku UI concept (English)](https://raw.githubusercontent.com/umaidango/renroku/main/docs/images/ui-en.png)

*Concept mockup — some screens are not implemented yet.*

## Mission

1. **Stop AI slop**
2. **Grow developers who create innovative technology**
3. **Never reduce the number of choices**

## Approach: humans write, AI assists

- Humans write the code. AI only takes care of chores and advice.
- The planned Computer Use feature (screen recognition and automated operation) exists to clear away chores and make more time for writing — not to write in your place.
- The agent's cursor is green with an "Agent" tag; the user's is grey. **You can always see who is operating the machine.**

<div class="cursors">
<figure>
<img src="../img/cursor-agent.svg" alt="Agent cursor (green, with an Agent tag)">
<figcaption>Agent cursor (green, with an "Agent" tag)</figcaption>
</figure>
<figure>
<img src="../img/cursor-user.svg" alt="User cursor (grey)">
<figcaption>User cursor (grey)</figcaption>
</figure>
</div>

## Characters

<section class="characters">
<div class="char-grid">
<div class="char-card">
<img class="char-face" src="../img/sparklin.svg" alt="Sparklin">
<img class="char-name" src="../img/name-sparklin.svg" alt="Sparklin">
</div>
<div class="char-card">
<img class="char-face" src="../img/char-munieru.svg" alt="Munieru">
<img class="char-name" src="../img/name-munieru.svg" alt="Munieru">
</div>
<div class="char-card">
<img class="char-face" src="../img/char-lucas.svg" alt="Lucas">
<img class="char-name" src="../img/name-lucas.svg" alt="Lucas">
</div>
</div>
</section>

## Pages

- **Home** — the entrance to your records
- **Clock** — a focus timer (the next thing to be built)
- **Log** — your records (the shell comes first, the contents follow)
- **Settings** — app settings

## Tech stack

- Language: C
- UI: GTK 4 (screens are built with Cambalache and loaded via GtkBuilder)
- Storage: SQLite
- Build: Meson + Ninja
- Platforms: Windows / Linux

## Current status

> Early development (pre-alpha). Window display and sidebar page switching are done; the focus timer is next.

## Links

- [Releases](releases.html) — the list of GitHub Releases
- [Docs](docs.html) — design and record templates
- [GitHub repository](https://github.com/umaidango/renroku) — the source code
