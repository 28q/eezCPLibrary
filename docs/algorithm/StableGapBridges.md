---
title: 整数挿入で隣接差 D 以下の連結成分数を最小化
documentation_of: ../../daily/algorithm/StableGapBridges.hpp
---

整数を昇順に並べ、値の差が $D$ を超える隣り合う品は違う班に置く。好きな整数を高々 $K$ 個挿入してよい。 最少班数と、それを達成するのに埋めるギャップを返す。

## API

`stable_gap_bridges(a,d,k)`。元値は符号付き64ビット、上限差 $D$ は正64ビット。結果の `bridged` は元の隣接値対とその間の必要挿入個数。空の袋は0班。

~~~cpp
#include "daily/algorithm/StableGapBridges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{1,10,18}; auto r=stable_gap_bridges(a,3,2); assert(r.groups==2 && r.bridged.size()==1);
}
~~~

## 正当性と計算量

幅 $g>D$ の切れ目を埋めるのに必要十分な個数は $\lfloor(g-1)/D\rfloor$。他の切れ目に影響せず一つ埋めるごとに班数が1減るので、費用の小さい順に予算内で買う。

時間 $O(N\log N)$、空間 $O(N)$。
