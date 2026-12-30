---
title: 費用1・2の辺重み半減操作で根から葉への距離和を閾値以下にする最小費用
documentation_of: ../../daily/algorithm/PricedTreeRoadHalvings.hpp
---

## 問題

重み付き根付き木で、道路ごとに 1 または 2 の費用で長さを切り捨て半減できる。全葉への距離和を上限以下にする最小費用を求める。

## API

`priced_tree_road_halvings(parent, length, price, budget)`。根以外で `price` は 1/2、根はダミー値 `(length,price)=(0,0)`。初期距離和が `uint64_t` に収まる入力を対象とし、超過は例外。

## 計算量

辺を 0 になるまで半減する全回数を $H$ とすると、時間 $O(N+H\log H)$、空間 $O(N+H)$。

## なぜ正しいか

辺の長さの削減に子孫葉数を掛けたものが総距離の削減量。各辺で連続する削減効果は非増加なので、同一単価から決まった回数使う最良値は効果の大きい順の累積和で得られる（同率なら先行操作を先に取る）。単価 2 の回数を試し、残りを満たす単価 1 の最少回数を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PricedTreeRoadHalvings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(priced_tree_road_halvings({-1,0,0},{0,8,2},{0,2,1},6)==2);
}
~~~
{% endraw %}
