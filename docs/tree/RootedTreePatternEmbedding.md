---
title: 根付き木パターンの埋め込み (RootedTreePatternEmbedding)
documentation_of: ../../daily/tree/RootedTreePatternEmbedding.hpp
---

根付きのパターン木と探索先の根付き森が与えられる。すべての親子辺を保つ、パターンから探索先への頂点の単射を求める。

## 問題例

部署の階層図に、指定した役割と直属関係を満たす小さなパターンを見つけ、対応する部署を列挙する。

## API

- `embed_rooted_tree_pattern(pattern_parent, host_parent, host_anchor = nullopt, compatible = ...)`。
- 親 ID は 0 始まりで、各位置が子の ID。親が子より大きい ID でもよい。根の親は `-1`。パターンは木一つまたは空、探索先は森。
- `host_anchor` を指定するとパターンの根をその頂点に固定する。未指定なら探索先の根以外にも置け、実現可能なパターン根の像のうち ID 最小を使う。子孫の像の辞書順は保証しない。
- `compatible(p,h)` はパターン頂点と探索先頂点の適合性。省略時はすべて適合する。ラベル比較などを渡せる。同じ頂点対では呼び出し順に依存しない判定を返すこと。木構造、部分木の大きさ、固定した根の位置だけで棄却できる組では、コールバックを呼ばない。
- 成功時は各パターン頂点の対応先 ID の列、失敗時は `nullopt`。空パターンは成功した空列。ただし入力の親配列やアンカーは空パターンでも検査する。範囲外の親・アンカーは std::out_of_range、親に閉路がある場合や非空パターンの根が複数なら std::invalid_argument。
- 余分な枝は無視するが、辺を長さ 2 以上の経路に置き換えることはできない。両親配列の長さはそれぞれ `INT_MAX - 1` 以下、各マッチング状態の候補辺数は `INT_MAX` 以下。超過は `std::length_error`。

## 計算量

時間 $O(P+H+PH\sqrt{P+H+1})$、領域 $O(P+H+PH)$。
$P,H$ はそれぞれパターン・探索先の頂点数で、適合判定を定数時間とします。空パターンまたは $P>H$ なら、親配列とアンカーを検査してから時間・領域 $O(1+P+H)$ で返る。一般には多くの頂点対を扱うため、大きな木同士には向かない。 C++20、AVX2 不要です。

部分木の組ごとに、パターン側の各子を互いに異なる探索先側の子へ割り当てられるかを二部マッチングで判定する。異なる子の部分木は互いに交わらないため、局所的な割当を連結できる。

```cpp
#include "daily/tree/RootedTreePatternEmbedding.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> pattern{-1, 0};
    const std::vector<int> host{-1, 0, 0, 1};
    const auto map = embed_rooted_tree_pattern(pattern, host, 1);
    assert((map == std::vector<int>{1, 3}));
}
```
