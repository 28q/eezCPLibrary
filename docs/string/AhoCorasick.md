---
title: 複数パターンの照合（Aho–Corasick）
documentation_of: ../../daily/string/AhoCorasick.hpp
---

## 問題

パターン辞書と文字列に対して、重なりも含めて登録IDごとの出現回数と0始まりの出現区間を求める。
区間の重なりを許す。同じパターンが複数回登録された場合も、ID ごとに結果を求める。

## API

名前空間は `eez::daily`。

- `AhoCorasick<>(patterns)`：ASCII 英小文字の固定辞書を登録する。パターン ID は登録順の0始まり。空パターンは位置0と末尾を含む全 $N+1$ 境界に1回ずつ現れる。
- `occurrence_counts(text)`：パターン ID ごとの出現回数。出現位置を列挙せずに数える。
- `for_each_match(text, visit)`：出現ごとに `visit(id,l,r)` を呼ぶ。区間は0始まりの $[l,r)$ で、右端の非減少順に列挙する。同じ右端での順番は保証しない。
- `advance(state,c)`：状態遷移。`for_each_output(state,visit)`：その状態で終わるパターン ID を列挙する。分割入力では状態と本文の位置を自分で保持する。空パターンも処理するなら最初の境界で `for_each_output(0,visit)` を1回呼び、その後は各文字の遷移直後だけ出力する。
- `states()` / `parent(v)` / `failure(v)` / `terminal_state(id)`：状態数、トライの親、失敗リンク、パターン終端。根は0で、その親・失敗リンクも0。`bfs_order()` は根からの幅優先順。状態番号・パターンIDの範囲外には `out_of_range`。
- `AhoCorasick<Sigma,Alphabet>` で別の文字集合も扱える。`Alphabet(c)` は `0..Sigma-1` の値を返す。辞書と本文の文字は宣言した集合に属すること。アルファベット関数が範囲外の値を返すと `invalid_argument`。

~~~cpp
#include "daily/string/AhoCorasick.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    const eez::daily::AhoCorasick<> ac(std::vector<std::string_view>{"aba", "ba", ""});
    const auto count = ac.occurrence_counts("ababa");
    assert((count == std::vector<std::size_t>{2, 2, 6}));
    int state = ac.advance(ac.advance(0, 'b'), 'a');
    assert(state == ac.terminal_state(1));
}
~~~

## 計算量

$P$ をパターン長の総和、$V$ を状態数、$\Sigma$ を文字集合サイズ、$N$ を本文長とする。

- 構築は時間 $O(P+Q+\Sigma V)$、空間 $O(\Sigma V+Q)$。
- 出現回数は時間 $O(N+V+Q)$。全列挙は時間 $O(N+Z)$（$Z$ は空語・重複IDを含む全出現数）。空の本文に出現がない場合は定数時間。
- 遷移は $O(1)$。頻繁な重み更新と合計値取得には [重み付き版](https://28q.github.io/eezCPLibrary/daily/string/weighted_aho_corasick.hpp.html) を使う。

## 検証

[Library Checker: Aho-Corasick](https://judge.yosupo.jp/problem/aho_corasick) で状態番号・親・失敗リンクを照合。
出現列挙と回数は独立の直接探索で確認。
