---
title: 森の成分重量制約付き最小切断
documentation_of: ../../daily/tree/TreeMassPartition.hpp
---

各頂点に非負整数の重さ、各辺に非負の切断費用を持つ無向森が与えられる。各成分の重さの和が上限 $B$ 以下となる最小費用の切断を求める。

## 問題例

重み付き森から辺を削除し、各連結成分の頂点重み和が上限以下となるよう削除費用の総和を最小化する。

親につながる成分の重さを状態とし、辺を残す・切る二通りを木 DP で比較する。

## API

`partition_tree_mass(mass, edges, capacity)`: 頂点重量列、`MassCutEdge{u,v,cost}`、成分上限を受け取ります。
戻り値は `optional<MassPartition>`。解の `cost`、`cut_edges`、`component` は最小切断費用、切断した辺の入力番号の昇順列、頂点ごとの成分番号です。
入力の森と辺費用を検査した後、一つでも重量が上限を超える頂点があれば `nullopt`。全頂点が上限以下なら、全辺を切れば必ず実現できます。
重さや費用 $0$、空の森も許します。自己ループ・平行辺を含む森でない入力は例外です。
辺費用の総和は `uint64_t` に収まる必要があり、超過は `std::overflow_error`。頂点重量と上限は `size_t` で、上限には `SIZE_MAX` を指定できない（`std::length_error`）。

## 計算量

頂点数を $N$、辺数を $M$ として、DP を行う場合の時間 $O(N(B+1)+M(B+1)^2)$、領域 $O(N(B+1))$。重さの実測総和で上限を縮めず、各頂点で長さ $B+1$ の表を持つので、上限が小さい入力向け。
重すぎる頂点がある場合は DP を作らず、検査だけで時間・領域 $O(N+M)$。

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
