---
title: 木の最短全域巡回における初回訪問時刻の重み付き和最小化
documentation_of: ../../daily/algorithm/FirstVisitWeightedTreeService.hpp
---

## 問題

各駅に増加率が付いた木が与えられる。根から全駅を訪れる時間を最小化し、その中で各頂点の初回到着時刻と増加率の積の和を最小化する。根への帰着を要求するか選択できる。

## API

`minimum(parent,rate,return_to_root)`。各辺は一時間、各頂点の初訪時刻×増加率が費用。$N\le 2\times10^5$、各増加率は $10^8$ 以下とし全中間値を `uint64_t` に収める。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

最短の帰着巡回では各子部分木を途中で抜けず、一回ずつ往復する。子の処理時間 $l$ と部分木の増加率和 $w$ に対し、隣接交換すると $l_a w_b\le l_b w_a$ の順が有利。終点自由なら最深の子一つだけを最後に片道で処理する必要がある。他の子は同じ比較順のままで、その子を末尾に移す費用差は後続の時間和・重み和から求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstVisitWeightedTreeService.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};std::vector<std::uint32_t> w{0,5,1};
    auto r=FirstVisitWeightedTreeService::minimum(p,w,false);assert(r.time==3 && r.cost==8);
}
~~~
{% endraw %}
