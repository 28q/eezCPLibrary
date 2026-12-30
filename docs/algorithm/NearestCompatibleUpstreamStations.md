---
title: 頂点型の互換表による各頂点の最近傍厳密祖先
documentation_of: ../../daily/algorithm/NearestCompatibleUpstreamStations.hpp
---

## 問題

根付き木の各駅の型と型どうしの互換表が与えられる。各駅に対し、その型と互換な厳密祖先のうち最も近い駅を求める。

## API

`NearestCompatibleUpstreamStations::find(parent,type,allowed)` は頂点番号列を返す。型は $[0,C)$、`allowed[current][ancestor]` は 0/1 の正方表であり、対称でなくてもよい。根の親は `-1`。

## 計算量

時間 $O(C^2+NC)$、空間 $O(N+C)$（入力表を除く）。

## なぜ正しいか

深さ優先探索中、現在の根道で各型の最後の出現駅だけを保持する。互換な全型の候補の中から最深のものを選んでから自分を追加し、退出時には以前の駅に戻す。よって自分を含めずに各型の最寄り祖先だけを比較できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NearestCompatibleUpstreamStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1},t{0,0,1};
    std::vector<std::vector<int>> ok{{0,1},{1,0}};
    assert(NearestCompatibleUpstreamStations::find(p,t,ok)==std::vector<int>({-1,-1,1}));
}
~~~
{% endraw %}
