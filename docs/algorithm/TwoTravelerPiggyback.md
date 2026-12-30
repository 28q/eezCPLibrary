---
title: 二始点から共通終点への合流前後の辺単価付き最短経路
documentation_of: ../../daily/algorithm/TwoTravelerPiggyback.hpp
---

## 問題

無向の交通網に二人の出発点と共通の目的地がある。別々に進む間は各人の単価、合流後は二人共通の単価を1辺ごとに支払う。最小費用と合流点を求める。

## API

`two_traveler_piggyback(n,edges,a,b,t,rate_a,rate_b,shared)` は `(最小費用,合流点)`、不可能なら `nullopt`。単価は非負32ビット。費用が同じなら最小番号の合流点。合流後は別れずに目的地へ進む（目的地での合流も可）。

## 計算量

$O(N+M)$ 時間・領域。

## なぜ正しいか

合流点を固定すれば、前半の二人の経路と後半の共通経路は独立に最短でよい。2つの始点と目的地からの3回の BFS で全候補を評価する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoTravelerPiggyback.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,2},{1,2},{2,3}};
    auto p=two_traveler_piggyback(4,e,0,1,3,3,3,1);assert(p && p->first==7 && p->second==2);
}
~~~
{% endraw %}
