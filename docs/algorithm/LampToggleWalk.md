---
title: 訪問頂点の二値状態を反転する指定最終状態の最短有向歩道
documentation_of: ../../daily/algorithm/LampToggleWalk.hpp
---

## 問題

頂点に到着するたびそのランプだけ反転する。有向隣接リスト・初期と目標の点灯列・始終点から最短の歩行を求める。

## API

`lamp_toggle_walk(g,p,q,start,goal,budget=5000000)` は始終点を含む最短頂点列、不能なら `nullopt`を返す。

開始時には反転しない。自己ループも一手。頂点数20以下、状態予算超過は length_error。

## 計算量

N は頂点数、M は辺数。 時間 $O((N+M)2^N)$、領域 $O(N2^N)$。

## なぜ正しいか

各頂点の到着回数の偶奇と現在地だけで次の状態が定まる。これらの組に対する幅優先探索で最短になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LampToggleWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=lamp_toggle_walk({ {1},{} },std::vector<int>{0,0},std::vector<int>{0,1},0,1); assert(a && a->size()==2);
}
~~~
{% endraw %}
