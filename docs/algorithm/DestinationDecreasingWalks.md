---
title: 目的地までの最短距離が毎回縮む経路数
documentation_of: ../../daily/algorithm/DestinationDecreasingWalks.hpp
---

## 問題

正重み無向交通網で終点への距離が単調減少する経路数。

## API

`destination_decreasing_walks(n,roads,s,t,mod)` の `DistanceWalkRoad{u,v,w}` は正重み無向辺。道を選ぶ順を区別し、多重辺も別々に数える。`s==t` の空路は1通り、未到達は0。法は正。

## 計算量

$O(N\log N+M\log M)$ 時間、$O(N+M)$ 領域。

## なぜ正しいか

終点までの最短距離で頂点を整列すると、使える向きの辺は全てより手前の頂点へ向く。よって始点距離のみを最適化する必要はなく、終点を1とする DAG 上の経路数 DP で数えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DestinationDecreasingWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<DistanceWalkRoad> e{{0,1,3},{1,2,1},{0,2,2}};
    assert(destination_decreasing_walks(3,e,0,2,100)==2);
}
~~~
{% endraw %}
