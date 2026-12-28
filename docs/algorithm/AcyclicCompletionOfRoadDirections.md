---
title: 向きが未定の道路を有向閉路なしに割り当てる
documentation_of: ../../daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
---

## 問題

方向が固定された道路と未定の道路を含む網が与えられる。固定済みの向きを保ち、すべてを向き付けて閉路を避けられるか判定し、一例を返す。

## API

`AcyclicCompletionOfRoadDirections::orient(n,roads)` は `optional<vector<pair<int,int>>>` を返す。`Road{from,to,fixed}` は固定または未定の道路。並列道路も許す。自己ループは向きと無関係に不可能。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

固定道路自体が閉路を含めば解は存在しない。そうでなければそのトポロジカル順に未定道路を前から後ろへ向けることで、固定道路も含めすべての辺が同じ順序を進むため、閉路を作らない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AcyclicCompletionOfRoadDirections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=AcyclicCompletionOfRoadDirections;
    std::vector<A::Road> e{{0,1,true},{1,2,true},{2,0,false}};
    auto z=A::orient(3,e);
    assert(z && (*z)[2]==std::make_pair(0,2));
}
~~~
{% endraw %}
