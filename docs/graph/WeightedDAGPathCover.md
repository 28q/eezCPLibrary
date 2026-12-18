---
title: 本数を指定できる DAG の最小費用パス被覆 (WeightedDAGPathCover)
documentation_of: ../../daily/graph/WeightedDAGPathCover.hpp
---

遷移費用と各頂点でのパス開始・終了費用を持つ DAG が与えられる。各頂点をちょうど一度使う頂点素パス被覆について、本数ごとに最小費用を求める。

## 問題例

各作業に引継ぎ費用、開始時の準備費用、終了時の撤収費用があるとき、指定人数で全作業を担当する最小費用と担当順を求める。

## API

- `WeightedDAGPathCover(n, arcs, endpoints={})`: `CostedDAGArc{from,to,cost}` と `DAGPathEndpointCost{start,finish}` の頂点別配列。端点費用を省略すると両方 0。
- `cost_by_path_count()[k]`: ちょうど $k$ 本で全頂点を覆う最小費用。不可能なら `nullopt`。
- `solve(k)`: 指定本数の最小費用・頂点列・入力辺 ID 列を返す。`solve()` は最小本数を第一に、総費用を第二に最小化する。
- 平行辺、単頂点パス、負費用を許す。入力は DAG。辺費用と全開始・終了費用の絶対値の総和は `INT64_MAX / 16` 以下。
- 元の辺を使って頂点を分割する。経路があるだけで隣接を許す鎖分割とは異なる。

## 計算量

構築 $O(N+M)$、各計算の時間 $O((N+1)(N+M+1)\log(N+M+2))$、領域 $O(N+M+1)$。
$N,M$ は頂点数・辺数です。全本数の費用は一回のフロー計算で得られます。復元のために `solve` を呼ぶと、その条件でフローを再計算します。 C++20、AVX2 不要です。

全頂点を単独パスにした費用を基準とする。辺を選んでパスを接続するたびに、遷移費用を足し、対応する開始・終了費用を引く。頂点の左右コピー間の最小費用マッチングで接続数を制御する。

```cpp
#include "daily/graph/WeightedDAGPathCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<CostedDAGArc> arcs{ {0, 1, 4}, {1, 2, 1} };
    const WeightedDAGPathCover index(3, arcs);
    const auto profile = index.cost_by_path_count();
    assert(profile[1] == 5 && profile[2] == 1 && profile[3] == 0);
    const auto answer = index.solve(2);
    assert(answer && answer->paths.size() == 2 && answer->cost == 1);
}
```
