---
title: 出次数上限付きの辺の向き付け (BoundedOutdegreeOrientation)
documentation_of: ../../daily/graph/BoundedOutdegreeOrientation.hpp
---

無向多重グラフと各頂点の出次数上限が与えられる。一部の方向が固定された辺を保ちつつ、すべての上限を満たす向き付けを求める。または最大出次数を最小にする。

## 問題例

各仕事に二人の担当候補がいるとき、固定担当を守って各人の最大担当件数を最小にする。上限が達成できない場合は仕事が集中する担当者集合も求める。

## API

- `BoundedOutdegreeOrientation(n,edges,fixed={})`: 無向辺 `(u,v)` を渡す。方向指定は辺ごとに `EdgeOrientation::Free`、`Forward`（u から v）、`Backward`（v から u）。省略時はすべて自由。
- `orient(upper)`: 頂点順の非負上限を頂点数と同じ個数で指定する。上限の負値・個数不一致は std::invalid_argument。解があるとき `feasible=true` と、入力向きに対する反転を表す `reversed` を返す。
- 実現不能なら feasible=false、reversed は空。`obstruction` が頂点集合 $S$。$S$ の内部辺（平行辺・自己ループも個別に数える）と、$S$ から外へ向く固定辺の本数の和が、$S$ 内の上限総和を超える。外から入る固定辺や自由な境界辺は数えない。
- `minimize_maximum()`: 最小の最大出次数、向き、上限を 1 小さくしたときの不可能性証明 `obstruction_below` を返す。最適値 0 では証明列は空で、空グラフなら向き列も空。各照会は固定方向の入力から独立。
- 平行辺・自己ループを許す。自己ループは出次数 1。上限の総和が辺数と等しければ、成功時はすべての上限がちょうど達成される。

## 計算量

構築 $O(N+M)$、上限判定 $O((N+2)^2(N+M+1))$、最小最大化 $O((N+2)^2(N+M+1)\log(M+2))$、領域 $O(N+M+1)$。
$N,M$ は頂点数・辺数です。最大流の頂点には元の頂点と始点・終点だけを使います。 C++20、AVX2 不要です。

初期の向きから出次数超過を流量として移動する。ある自由辺に 1 流したら向きを反転する。不可能な場合は最小カットから上限に収まらない頂点集合を得る。

```cpp
#include "daily/graph/BoundedOutdegreeOrientation.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {0, 2} };
    const BoundedOutdegreeOrientation solver(3, edges);
    const auto result = solver.minimize_maximum();
    assert(result.maximum_outdegree == 1 && !result.obstruction_below.empty());
}
```
