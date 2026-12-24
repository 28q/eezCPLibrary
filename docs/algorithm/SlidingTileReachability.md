---
title: 空白一個のスライドパズルの到達性
documentation_of: ../../daily/algorithm/SlidingTileReachability.hpp
---

長方形盤面 $P,Q$ が同じ $0,\ldots,HW-1$ の順列であるとき、空白 $0$ と上下左右の隣のタイルを何度でも交換して $P$ を $Q$ にできるかを判定する。

## API

`sliding_tile_reachable(p,q)`（名前空間 `eez::daily::board`）

`bool`。形不一致は偽。形が一致する場合に範囲外・重複ラベルがあれば `invalid_argument`。空盤面同士は真。手数や交換列は返さない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlidingTileReachability.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!sliding_tile_reachable({{0,1,2},{3,4,5}},{{0,2,1},{3,4,5}}));
}
~~~
{% endraw %}

## 判定の根拠

一手は置換の符号と空白の市松色を同時に変える。両辺が $2$ 以上の長方形では古典的なスライドパズルのパリティ定理により、これらの変化量の一致は十分でもある。置換のサイクル数から符号を求める。一列または一行だけなら非空白タイルの順序が不変で、これが必要十分。

## 計算量と契約

時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

パリティ定理の背景：Johnson・Story の長方形盤面の結果について、[Parity Property of Hexagonal Sliding Puzzles](https://pmc.ncbi.nlm.nih.gov/articles/PMC12152070/) の導入に整理がある。
