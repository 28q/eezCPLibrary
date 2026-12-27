# 列操作カタログを更新する

1. 定義済みの操作・入力・戻り値を1組の契約として、実装、独立した小規模テスト、対応する `docs/` のガイドを追加する。単なるパラメータ違いや同じ問題の別名は新規カードにしない。
2. `static/_data/sequence_operations/` に既存形式の行を追加する。`id` は恒久的な英小文字・数字・ハイフンのID、`path` は実在するヘッダー。1ヘッダーに複数の操作を載せるときは、各行の `anchor` に対応する明示的な `<a id="…"></a>` をガイドに1個だけ置く。
3. `static/_data/sequence_operation_sections/<family>.json` の適切な小見出しの `ids` にIDを1回だけ加える。`family` は `perm`・`range`・`text`・`multiset`・`grid`・`transport` のいずれか。別分類にも置きたい語は重複カードではなく日英の `aliases` へ入れる。問題番号は確認できたものだけ載せる。
4. リポジトリのルートで `python3 .verify-helper/docs/check-operation-catalog.py` を実行する。公開前に Documentation site CI が実際のJekyll出力・リンク先・例・ホーム検索索引まで照合する。PR専用の `preview_missing.py` は生成済みメタデータが遅れても原稿からガイドを検証できるようにするだけで、verifyや公開の合格扱いは変更しない。

C++例の二重の開き中括弧は空白で分けるか、コードフェンス全体を Liquid の raw/endraw で保護する。Markdown表のTeXでは、生の縦棒を `\lvert`、`\rvert`、`\mid` などに置き換える。

カタログの `problem`・`result` は Markdown として表示する。数式は `$...$` で囲み、API名・戻り値はバッククォートでコードとして記す。TeXコマンドを数式の外に置かない。小分類には任意の `description` を付け、操作・制約の意味を説明できる。

検索語はカード自身の題名・説明・戻り値・ID・パス・`aliases` から取得する。分類名だけの一致で、その分類の全カードを検索結果にしない。日本語・英語の同義語は `sequence-operation-text.js` に定義し、特定の問題だけに当てはまる言い換えは、そのカードの `aliases` に加える。
