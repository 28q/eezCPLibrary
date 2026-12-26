---
title: 経路最小輸送量を総費用で割った効率を最大にする
documentation_of: ../../daily/algorithm/CapacityFeeRouteRatio.hpp
---

## 問題

各辺に正の費用と一回の輸送上限がある。経路を一つ選び最小辺容量対総費用の最大比を正確に返す。

## API

`capacity_fee_ratio(n,roads,s,t)`。`FreightPipe{u,v,fee,capacity}` は費用・容量が正の無向路。$s\ne t$。`(経路の最小容量,総費用)` を返し、到達不能なら `nullopt`。浮動小数を使わずに比較する。

## 計算量

異なる容量が $B$ 種で、時間 $O(B(N+M)\log(N+M)+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

最適解の容量は必ずある道路の容量のいずれか。候補 $c$ 以上の道路に限定すれば、$c$ を輸送できる最少費用が最短路で求まる。最適経路の真の容量を選んだ反復はその最適値に達する。比の比較に既存のオーバーフローしない有理数比較を用いる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CapacityFeeRouteRatio.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<FreightPipe>e{{0,2,2,2},{0,1,2,9},{1,2,3,9}};
    auto x=capacity_fee_ratio(3,e,0,2);assert(x && x->first==9 && x->second==5);
}
~~~
{% endraw %}
