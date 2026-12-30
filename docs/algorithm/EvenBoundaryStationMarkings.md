---
title: 境界辺数が偶数となる K 頂点部分集合数
documentation_of: ../../daily/algorithm/EvenBoundaryStationMarkings.hpp
---

## 問題

無向道路網で赤駅をちょうど K 個選ぶ。異なる色の駅を結ぶ道路が偶数本になる色分けを数える。

## API

`even_boundary_station_markings(n, roads, k)`。$0\le K\le N<998244353$。平行辺は区別し、自己ループは境界に寄与しない。

## 計算量

時間・空間ともに $O(N+M)$（法を固定）。

## なぜ正しいか

赤頂点の次数和は赤同士の辺を二回、赤青の辺を一回数える。したがって境界本数が偶数なのは、赤く選んだ奇次数頂点が偶数個のとき。奇次数群・偶次数群から選ぶ組合せ数を足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EvenBoundaryStationMarkings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(even_boundary_station_markings(3,{{0,1},{1,2}},1)==1);
}
~~~
{% endraw %}
