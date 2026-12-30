---
title: 二種類の頂点集合を交互に進む評価値差制約付き最短到達数
documentation_of: ../../daily/algorithm/AlternatingBarterChain.hpp
---

## 問題

二者の品ごとに両者の評価額がある。受取側が評価0なら終了、それ以外は直前と近い評価の品を返す。各開始品の最少贈答回数。

## API

`alternating_barter_chains(left,right,gap)`。各品 `BarterValue{left,right}` は非負の `uint32_t` 評価。両側の所有数は異なってよい。`pair<vector<int>,vector<int>>` はそれぞれを最初に渡したときの個数で、失敗は -1。

## 計算量

全品数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

受け取った品の評価が 0 となる状態を始点に、贈答の向きを反転して BFS する。返信した人の評価が $v$ のとき、一つ前の品の評価は $[v-D,v]$ に限られる。評価順の集合から未探索の品だけを列挙、削除するので一品は一度しか列挙されない。最短の贈答列は単純なので同じ品を使い回さない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingBarterChain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<BarterValue> l{{1,1},{5,0}},r{{4,2},{1,4}};
    assert((alternating_barter_chains(l,r,1).first==std::vector<int>{3,1}));
}
~~~
{% endraw %}
