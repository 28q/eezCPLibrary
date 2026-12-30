---
title: 共通時間帯の使用禁止付き辺と通常辺による最遅出発時刻
documentation_of: ../../daily/algorithm/LastDepartureTransitBlackout.hpp
---

## 問題

道路ごとにバスと徒歩の所要時間がある。共通の休止時間帯にバスに乗らず、指定の締切までに着く最も遅い出発時刻を求める。

## API

`LastDepartureTransitBlackout::times(n,roads,goal,deadline,begin,end)` は駅別時刻列を返す。`Road{u,v,bus,walk}` は無向、所要時間は正の `uint32_t`。$0\le begin<end$。バスは `begin` ちょうどに下車、`end` ちょうどに乗車できる。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

隣駅への到着限界を $t$ とすると徒歩の最遅出発は $t-w$。バス時間を $b$ とし、$t-b$ が休止終了以後ならその時刻、そうでなければ $\min(t,begin)-b$ が最遅。両者の最大は $t$ について単調かつ $t$ 以下なので、終点からの最大優先度探索で最遅時刻を確定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastDepartureTransitBlackout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LastDepartureTransitBlackout;
    std::vector<P::Road> r{{0,1,2,6}};
    auto t=P::times(2,r,1,7,3,6);
    assert(t[0]==1 && t[1]==7);
}
~~~
{% endraw %}
