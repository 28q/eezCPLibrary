---
title: 本数を指定できる DAG の最小費用パス被覆 (WeightedDAGPathCover)
documentation_of: ../../daily/graph/WeightedDAGPathCover.hpp
---

遷移費用と各頂点でのパス開始・終了費用を持つ DAG が与えられる。各頂点をちょうど一度使う頂点素パス被覆について、本数ごとに最小費用を求める。

## 問題例

各作業に引継ぎ費用、開始時の準備費用、終了時の撤収費用があるとき、指定人数で全作業を担当する最小費用と担当順を求める。

## API

- `WeightedDAGPathCover(n, arcs, endpoints={})`: `CostedDAGArc{from,to,cost}` と `DAGPathEndpointCost{start,finish}` の頂点別配列。端点費用を省略するか空列を渡せば両方 0。空でない端点費用列の長さは $N$。違えば `std::invalid_argument`。
- `cost_by_path_count()`: 大きさ $N+1$ の optional 費用列。添字 $k$ にちょうど $k$ 本の最小費用が入り、実現できなければ `nullopt`。非空グラフで添字 0 は nullopt、空グラフで添字 0 は費用 0。
- `solve(k)`: 実現可能なら最小費用とパス列。不可能な本数は `nullopt`、$k<0$ または $k>N$ は std::out_of_range。
  各パスには `vertices` と入力辺 ID 列 `edges` があり、$i$ 番目の辺は $i$ 番目の頂点から次の頂点へ向かう。
  `solve()` は本数を第一に、費用を第二に最小化する。たとえ別の本数の方が安くても、それを選ぶ API ではない。
- 平行辺、単頂点パス、負費用を許す。入力は DAG。辺費用と全開始・終了費用の絶対値の総和は `INT64_MAX / 16` 以下。
- 元の辺を使って頂点を分割する。経路があるだけで隣接を許す鎖分割とは異なる。

## 計算量

非空グラフでは構築 $O(N+M)$、各計算の時間 $O(N(N+M)\log(N+M+2))$、領域 $O(N+M)$。
空グラフは定数時間・領域。$N,M$ は頂点数・辺数です。全本数の費用は一回のフロー計算で得られます。復元のために `solve` を呼ぶと、その条件でフローを再計算します。単頂点だけに分ける `solve(N)` では流量が $0$ なので、ネットワーク構築とパス復元だけを $O(N+M)$ 時間で行います。 C++20、AVX2 不要です。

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
