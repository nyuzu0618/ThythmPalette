# ClaudeRules 使い方

```
ClaudeRules/
├─ ClaudeChat/   … Claude Chat 用（仕様・図・チケットを作る側）
└─ ClaudeCode/   … Claude Code 用（チケットを実装する側）
```

---

## ClaudeChat の入れ方
1. Claude で新しいプロジェクトを作る。
2. `ClaudeChat/ChatRules.md` の中身を、プロジェクトの「指示（Instructions）」に貼る。
3. あとはプロジェクト内でゲームのアイディアを話せば、ルールに沿って進みます。

## ClaudeCode の入れ方
1. `ClaudeCode/` の **中身** をゲームのリポジトリ（作業フォルダ）の一番上にコピーする。
   `ClaudeCode` フォルダごとではなく、中身をコピーしてください。
2. どちらかを行う：
   - `setup.bat` をダブルクリックする（`dot_claude` が `.claude` に変わる）
   - または何もせず Claude Code を起動する（初回に Claude Code が同じことを行います）
3. Claude Code を起動して `run` と打つ。1枚目の環境構築チケットから始まります。

※ `.claude` は隠しフォルダ扱いの名前のため、配布用では `dot_claude` にしています。

### 最初に記入するところ
- `CLAUDE.md` 7章「pull 停止条件」
- `CLAUDE.md` 10章「コンパイル確認の方法」は、環境構築チケットで Claude Code が記入します。

### コマンド
| コマンド | 内容 |
|---|---|
| `run` / `/run` | チケットを順番に実行 |
| `report` / `/report` | 引き継ぎ書を作る |
| `review` / `/review` | 今回やったことを詳しく確認 |
| `status` / `/status` | 進み具合を短く表示 |

---

## Chat → Code の受け渡し
Chat で作った図とチケットは、表示されたパスの通りにリポジトリへ保存します
（Claude Code に「このファイルを保存して」と貼っても、人が手で保存しても構いません）。
