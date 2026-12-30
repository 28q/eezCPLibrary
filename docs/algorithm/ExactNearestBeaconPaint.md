---
title: 指定頂点集合への最近傍距離が指定値となる黒頂点集合の構成
documentation_of: ../../daily/algorithm/ExactNearestBeaconPaint.hpp
---

## 問題

道路網上の複数地点で最も近い黒い標識までの距離が指定値。可能なら配置を構成。

## API

`exact_nearest_beacons(n,edges,requirements)` は各頂点の黒標識の有無を0/1列で返す。`requirements` は `(観測駅,要求距離)` の組で非負。判定対象に少なくとも1個の黒標識が必要。矛盾なら `nullopt`。最大数の黒標識を置く解を返す。

## 計算量

要求数 $K$ に対し時間 $O((K+1)(N+M))$、領域 $O(N+M)$。

## なぜ正しいか

各要求距離より真に近い全頂点は白でなければならない。それ以外を全部黒にするのが、どの要求にも違反しない候補の中で最も黒が多い。この配置で要求距離ちょうどに黒がなければ、黒を減らしても達成できない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactNearestBeaconPaint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2}}, req{{0,2}};
    assert(exact_nearest_beacons(3,e,req)==std::optional<std::vector<int>>({{0,0,1}}));
}
~~~
{% endraw %}
