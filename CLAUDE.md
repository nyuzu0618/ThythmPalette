# プロジェクトルール（Claude Code 用）

このファイルは Claude Code が起動時に読むルールです。人が読んでも分かるように書いています。

---

## 0. 初回セットアップ（最初に必ず確認）

`dot_claude/` フォルダがある場合は、作業の前に次を行う。

1. `dot_claude/commands/` の中身を `.claude/commands/` に移す（`.claude/` がなければ作る）。
2. 移し終えたら `dot_claude/` と `setup.bat` を削除してよいか人に確認し、了承を得たら削除する。
3. 「セットアップ完了。次回の起動から /run などが使えます」と伝える。

※ 人が先に `setup.bat` を実行していれば、この手順は不要（`dot_claude/` は無くなっている）。
※ `.claude/commands/` が無くても、`run` などのコマンドは `dot_claude/commands/` の手順ファイルを読んで実行できる。

---

## 1. フォルダ構成

```
CLAUDE.md                 … このルール
.claude/commands/         … コマンドの手順（run / report / review / status）
docs/class/               … クラス図（PlantUML .puml）
docs/sequence/            … シーケンス図（PlantUML .puml）
tickets/                  … チケット（1枚1ファイル）
tickets/_TEMPLATE.md      … チケットのひな形
reports/                  … 最新の report を1件だけ置く
reports/archive/          … 過去の report
questions.md              … 急ぎでない質問の置き場
```

- 図・チケット・ルールはそれぞれ別ファイルにする。
- 図とチケットは、Chat で決めたものを Claude Code が入れるのが基本。人が手で入れることもある。
  → 人が入れた場合もあるので、run 開始時は必ず git の差分で確認する（6章）。

---

## 2. コマンド

次の入力は、スラッシュの有無に関係なく同じコマンドとして扱う。

| 入力 | 手順ファイル |
|---|---|
| `run` または `/run` | `.claude/commands/run.md` |
| `report` または `/report` | `.claude/commands/report.md` |
| `review` または `/review` | `.claude/commands/review.md` |
| `status` または `/status` | `.claude/commands/status.md` |

スラッシュなしで入力された場合は、該当する手順ファイルを読んでその通りに実行する。
`.claude/commands/` が無い場合は、`dot_claude/commands/` の同名ファイルを読む。

---

## 3. チケット

### ファイル名
`区分_番号_目的.md`（例：`01_01_環境構築.md`、`02_03_プレイヤー移動.md`）

- 区分 01 は環境構築とする。
- 実行順は ファイル名の昇順。

### 中身
`tickets/_TEMPLATE.md` に従う。必須項目は **対象クラス** と **完了条件**。

### 状態
チケット内の「状態」は Claude Code が更新する：`未着手` → `進行中` → `完了`（または `保留`）

---

## 4. 作業の進め方

1. チケットを1枚ずつ、ファイル名の順に行う。
2. 対象クラス・対象ファイル以外は触らない。範囲外のファイルが必要になったら **止まって確認する**。
3. 完了条件を満たし、**コンパイルが通る**ことを確認したら、状態を `完了` にする。
4. 1枚終えるごとに、`reports/` の report に作業内容を追記する（引き継ぎのため）。

### 確認の分担
- Claude Code：コンパイル（ビルド）が通るかを確認する。
- 人：Unity / UE のエディタ上で動作を確認する。
- **区分の最後のチケットが終わったら止まり、人のエディタ確認を待つ。**
  チケットに `エディタ確認: 要` と書かれている場合は、そのチケットの後でも止まる。
- 人が「確認OK」と入力したら次の区分へ進む。不具合があると言われたら、内容を聞いて修正する。

---

## 5. 停止条件（run を止めるとき）

次のどれかに当たったら、その時点で止まって report を書く。

1. 今どうしても必要な質問があるとき（急ぎでない質問は 8章）
2. エラーが起き、人の確認が必要なとき
3. コンテキストの目安：**チケットを3枚完了したとき**
4. 区分が終わったとき（エディタ確認待ち）
5. git のコンフリクトが起きたとき
6. チケットの範囲外のファイルが必要になったとき
7. 実行するチケットの順番が前後するとき（6章）
8. report の「pull 停止条件」に当たったとき（7章）

止まったあと、人は必要に応じて `/clear` か `/compact` を実行してから次の run を打つ。

---

## 6. 仕様変更への対応

run 開始時に、前回 report に書かれたコミット以降で `docs/` と `tickets/` に変更があるかを確認する。

- 変更があれば、影響を受けるチケットを一覧にして報告する。
- **完了済みのチケットに影響がある場合、そのチケットを直接直さない。**
  次のどちらかで対応する：
  - Claude Code が新しいチケットを作る（人の了承を得てから）
  - Chat で作ったチケットが追加されるのを待ち、それを run する
- 新しいチケットによって **実行順が前後する場合は、run を始める前に人に確認する。**

---

## 7. git

### run 開始時
1. `reports/` の最新 report を読む。
2. report の「pull 停止条件」に当たれば止まって確認する。
3. `git fetch` で最新か確認し、最新でなければ `git pull` する。

### コミット
タイミングは次の2つ：
- 区分が終わったとき（例：01_01〜01_05 が全部終わったとき）
- run が終わったとき（区分の途中でも）

メッセージ形式：
```
[01] 環境構築 01_01〜01_05 完了
[02] プレイヤー 02_01〜02_02（途中）
```

### push
run 終了時に push する。

### コンフリクト
- 自分で解決しない。止まって、対象ファイルと衝突内容を示す。
- 「人が直す」か「Claude が直す」かを人に聞き、その指示に従う。

### 禁止
- `git push --force` / `git reset --hard` は使わない。
- 履歴の書き換えはしない。

### pull 停止条件（人が記入）
<!-- ここに pull を止める条件を書く。例：report に「未 push の作業あり」と書かれているとき -->

---

## 8. 質問の扱い

- 今必要な質問 → 止まって聞く。
- 今は必要ない質問 → `questions.md` に追記し、**仮の判断** を書いて作業を続ける。report にも件数を書く。

---

## 9. 禁止事項・注意

- チケットの範囲外のファイルは変更しない（必要なら確認）。
- プロジェクト設定ファイル（`.uproject`、`*.Build.cs`、`ProjectSettings/`、`Packages/manifest.json` など）は確認してから変更する。
- Unity の `Library/`、UE の `Binaries/` `Intermediate/` `Saved/` は触らない・コミットしない。
- ファイルの削除は確認してから行う。

---

## 10. コンパイル確認の方法（環境構築で記入）

<!-- 環境構築チケットで決めたコマンドをここに書く。
例 Unity：Unity.exe -batchmode -quit -projectPath . -logFile build.log
例 UE  ：Engine\Build\BatchFiles\Build.bat <Project>Editor Win64 Development <Path>\<Project>.uproject
-->

エンジン：DxLib（C++20）＋ Visual Studio
バージョン：Visual Studio 2026（プラットフォームツールセット v145）／DxLib のバージョンは未確認（questions.md Q1）
ソリューション：`ThythmPalette/ThythmnPalette/ThythmnPalette.slnx`
コマンド（Windows の「Developer PowerShell for VS」でリポジトリ直下から実行）：
```
msbuild ThythmPalette\ThythmnPalette\ThythmnPalette.slnx /p:Configuration=Debug /p:Platform=x64 /m
```

### クラウドセッションで動かす場合
- Claude Code がクラウドの Linux コンテナで動いているときは、MSVC と DxLib が無いためコンパイル確認ができない。
- その場合は **人が Visual Studio でビルドして結果を伝える**。
- run のたびに、コンパイル確認をどうするか（人が確認するか）を人に確認する。
