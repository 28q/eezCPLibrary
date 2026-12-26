---
title: 同じ型を買うほど価値が逓減する品を重さ予算で選ぶ
documentation_of: ../../daily/algorithm/DiminishingItemKnapsack.hpp
---

種類 $i$ を $k$ 個買うと重さは $kw_i$、価値は $kv_i-k^2$。何も買わなくてもよい。 重さの合計が上限以下の最大価値を求める。

## API

`diminishing_item_knapsack(types,capacity)`。重さは正32ビット、価値係数・容量は非負32ビット。返値は64ビット。

~~~cpp
#include "daily/algorithm/DiminishingItemKnapsack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,5},{3,7} }; assert(diminishing_item_knapsack(a,6)==10);
}
~~~

## 正当性と計算量

一種類の限界価値は $v_i-1,v_i-3,\ldots$ と降順。同じ重さ $w$ の品をまとめると、$k$ 個の最大価値は正の限界価値全体の上位 $k$ 個の和である。各列の先頭をヒープで順に取り出すことは個数の前提も満たす。重さ群ごとの累積最適値を通常の選択DPで結合する。

容量 $B$、種類数 $N$ に対して時間 $O(N\log(N+2)+(B^2+B\log(N+2))\log(B+2))$、空間 $O(N+B)$。
