---
title: 重み (A_i+B_j) mod M の完全有向グラフ最短路
documentation_of: ../../daily/algorithm/ResidueFareNetwork.hpp
---

## 問題

都市i→jの料金が (A_i+B_j) mod M の全結合網、辺列挙なしに最短運賃。

## API

`residue_fares(a,b,m,source)` は各都市の最短料金を `uint64_t` の列で返す。`a,b` は同長の `uint32_t` 列、`m>0`、都市番号は 0 始まり。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

円周 $M$ 上に乗車座標 $-A_i$ と降車座標 $B_j$ を置く。時計回りの距離はちょうど規定料金である。都市から乗車座標へ・降車座標から都市へ無料辺を張り、隣り合う座標間だけを結べば、都市間の任意の旅を同じ費用で再現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ResidueFareNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,7,0}, b{8,9,5};
    auto d=residue_fares(a,b,10,0); assert(d[1]==2 && d[2]==4);
}
~~~
{% endraw %}
