---
title: 森の成分重量制約付き最小切断
documentation_of: ../../daily/tree/TreeMassPartition.hpp
---

各頂点に非負整数の重さ、各辺に非負の切断費用を持つ無向森が与えられる。各成分の重さの和が上限 $B$ 以下となる最小費用の切断を求める。

## 問題例

木状の道路網を、各地区の人口合計が上限以下となるように最小費用で分割する。

親につながる成分の重さを状態とし、辺を残す・切る二通りを木 DP で比較する。

## API

`partition_tree_mass(mass, edges, capacity)`: 頂点重量列、`MassCutEdge{u,v,cost}`、成分上限を受け取ります。
戻り値は `optional<MassPartition>`。解の `cost`、`cut_edges`、`component` は最小切断費用、切断した辺の入力番号の昇順列、頂点ごとの成分番号です。
一つでも重量が上限を超える頂点があれば `nullopt`。全頂点が上限以下なら、全辺を切れば必ず実現できます。
重さや費用 $0$、空の森も許します。自己ループ・平行辺を含む森でない入力は例外です。
辺費用の総和は `uint64_t` に収まる必要があります。擬多項式のため上限が小さい入力向けです。

## 計算量

頂点数を $N$ として、$B>0$ では時間 $O(NB^2)$、領域 $O(NB)$。
$B=0$ では、時間・領域とも $O(N)$。辺数は森なので $N$ 以下に抑えられます。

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
