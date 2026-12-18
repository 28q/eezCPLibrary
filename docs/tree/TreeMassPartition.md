---
title: 森の成分重量制約付き最小切断 (TreeMassPartition)
documentation_of: ../../daily/tree/TreeMassPartition.hpp
---

各頂点に非負整数の重さ、各辺に非負の切断費用を持つ無向森が与えられる。各成分の重さの和が上限 $B$ 以下となる最小費用の切断を求める。

## 問題例

木状の道路網を、各地区の人口合計が上限以下となるように最小費用で分割する。

親につながる成分の重さを状態とし、辺を残す・切る二通りを木 DP で比較する。

## API

`partition_tree_mass(mass, edges, capacity)`: 頂点重量列、`MassCutEdge{u,v,cost}`、成分上限を受け取ります。
`MassPartition{cost, cut_edges, component}` は最小切断費用、切断した辺の入力 ID、各頂点の成分番号です。
上限を超える頂点があれば `nullopt`。重さや費用 $0$ も許します。
辺費用の総和は `uint64_t` に収まる必要があります。擬多項式のため上限が小さい入力向けです。

## 計算量

時間 $O(N(B+1)^2)$、領域 $O(N(B+1))$。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/tree/TreeMassPartition.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::size_t> mass{2, 1, 2};
    const std::vector<MassCutEdge> edges{ {0, 1, 7}, {1, 2, 3} };
    assert(partition_tree_mass(mass, edges, 3)->cost == 3);
}
```
