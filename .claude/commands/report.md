---
description: その時点の引き継ぎ書を作る
---

# report

## 手順
1. `reports/` に既にある report を `reports/archive/` に移す（`reports/` には最新1件だけ置く）。
2. 下の書式で新しい report を作る。
   ファイル名：`report_YYYY-MM-DD_連番.md`（例：`report_2026-12-07_003.md`）
3. run の途中でなければ、この report だけをコミットしてよい。

## 書式

```markdown
# report_YYYY-MM-DD_連番

## 状態
- push 済み：はい / いいえ
- 最終コミット：<ハッシュ>
- エディタ確認待ち：なし / 区分 XX

## 今回行ったチケット
- 01_01_環境構築：完了 … 何をしたか1〜2行

## 変更したファイル
- path/to/file

## 次に行うチケット
- 01_02_xxxx

## 出てきた質問
- 今答えが必要なもの：
- questions.md に追記したもの：N件

## 未解決のエラー・仮実装（TODO）
- 

## 仕様・クラス図とのずれ（Chat 側に戻す内容）
- 

## 人に確認してほしいこと
- 
```
