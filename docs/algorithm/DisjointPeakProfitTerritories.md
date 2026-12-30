---
title: 互いに素な非空連結部分集合の一区画平均利益最大化
documentation_of: ../../daily/algorithm/DisjointPeakProfitTerritories.hpp
---

## 問題

重み付き木から互いに素な非空連結区域を選ぶ。一区域当たり利益を最大化し、同率なら区域数を最大にする。

## API

`disjoint_peak_profit_territories(parent, weight)` は `{average, count, total}` を返す。頂点重みは符号付き 32 ビット。隣接する別区域も許す。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

各区域の利益は単独連結区域の最大利益 $B$ 以下なので、最高平均は $B$ で、選ぶ区域は全て利益 $B$ でなければならない。第 1 パスで下向き連結区域の最大を求める。第 2 パスでは $B$ を得た最下位の区域を確定して親に渡さない。これを跨ぐ最適解の区域は根側に通じる高々一つで、利益 $B$ の今回の区域に交換できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointPeakProfitTerritories.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=disjoint_peak_profit_territories({-1,0,1},{3,-8,3});
    assert(p.average==3 && p.count==2 && p.total==6);
}
~~~
{% endraw %}
