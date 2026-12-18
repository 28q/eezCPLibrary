---
title: 複数パターンの照合（Aho–Corasick）
documentation_of: ../../daily/string/AhoCorasick.hpp
---

## 問題

パターン列 $P_0,\ldots,P_{Q-1}$ と文字列 $S$ に対して、各パターンと等しい連続区間をすべて求める。
区間の重なりを許す。同じパターンが複数回登録された場合も、ID ごとに結果を求める。

## API

名前空間は `eez::daily`。

- `AhoCorasick<>(patterns)`：英小文字の固定辞書を登録する。空パターンも登録でき、全境界に 1 回ずつ現れる。
- `occurrence_counts(text)`：パターン ID ごとの出現回数。出現位置を列挙せずに数える。
- `for_each_match(text, visit)`：出現ごとに `visit(id,l,r)` を呼ぶ。区間は $[l,r)$、右端の昇順。同じ右端での順番は指定しない。
- `advance(state,c)`：状態遷移。`for_each_output(state,visit)`：その状態で終わるパターン ID を列挙する。分割入力を扱う際は状態を引き継げる。
- `states()` / `parent(v)` / `failure(v)` / `terminal_state(id)`：状態数、トライの親、失敗リンク、パターン終端。根は $0$。
- `AhoCorasick<Sigma,Alphabet>` で別の文字集合も扱える。`Alphabet(c)` は `0..Sigma-1` の値を返す。入力範囲外の値は例外。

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
- 出現回数は時間 $O(N+V+Q)$。全列挙は時間 $O(N+Z)$（$Z$ は出現数）。
- 遷移は $O(1)$。頻繁な重み更新と合計値取得には [重み付き版](weighted_aho_corasick.md) を使う。

## 検証

[Library Checker: Aho-Corasick](https://judge.yosupo.jp/problem/aho_corasick) で状態番号・親・失敗リンクを照合。
出現列挙と回数は独立の直接探索で確認。
