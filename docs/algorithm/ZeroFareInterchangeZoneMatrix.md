---
title: 所属集合ごとの重み0連結性判定と縮約グラフの全対最短路
documentation_of: ../../daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
---

## 問題

道路ごとの非負運賃と各駅の所属区域が与えられる。各区域内の全駅が無料で往来可能であるか調べ、可能なら全区域対の最少運賃表を求める。

## API

`ZeroFareInterchangeZoneMatrix::build(zone,k,roads)` は区域内無料連結に失敗すれば `nullopt`、成功時は $K\times K$ の `int64_t` 行列を返す。到達不能は `-1`。区域 ID は $[0,K)$、全区域を非空とする。`Road{u,v,fare}` は無向、運賃は `uint32_t`。

## 計算量

時間 $O((N+M)\alpha(N)+K^3)$、空間 $O(N+K^2)$。

## なぜ正しいか

無料辺だけの連結成分で、同一区域のすべての駅が同成分であることを確認する。判定に他区域を経由する無料路も含める。一旦これが成立すれば同一区域内でどの乗換駅へも無料で移れ、区域ごとに縮約しても全運賃が保存される。区域間辺の最小運賃を置き、経由区域を順次許した全対最短路を計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> z{0,1,0,2};
    using Road=ZeroFareInterchangeZoneMatrix::Road;
    std::vector<Road> e{{0,1,0},{1,2,0},{2,3,5}};
    auto d=ZeroFareInterchangeZoneMatrix::build(z,3,e);
    assert(d && (*d)[0][2]==5);
}
~~~
{% endraw %}
