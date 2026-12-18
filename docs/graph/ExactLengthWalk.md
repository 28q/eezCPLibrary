---
title: ちょうど指定本数の辺を通る最小費用の歩道 (ExactLengthWalk)
documentation_of: ../../daily/graph/ExactLengthWalk.hpp
---

重み付き有向多重グラフが与えられる。指定した始点・終点に対し、ちょうど $K$ 本の辺を通る歩道の最小費用を求める。

## 問題例

道路の通過回数が指定されたとき、同じ道路を繰り返し通ることも許して、最安の移動列を求める。

## API

- `ExactLengthWalkIndex(n,arcs,max_length,max_cells=2000000)`: `ExactWalkArc{from,to,cost}` の列を前処理する。
- `cost(s,t,k)`: ちょうど $k$ 本の辺を通る最小費用。存在しなければ `nullopt`。
- `walk(s,t,k,output_limit=1000000)`: 同じ最小費用と、元の頂点 ID・辺 ID の列を返す。存在する歩道の辺数が出力上限を超えれば例外。
- 閉路・自己ループ・平行辺・負重みを許す。長さは辺数であり、同じ頂点や辺を繰り返してよい。長さ $0$ では始点と終点が同じ場合のみ費用 0。
- 各問い合わせは `max_length` 以下。総セル数が `max_cells` 以下かつ、最大長と辺費用絶対値の最大の積が `INT64_MAX` 以下であること。

## 計算量

構築 $O(M+N^3\log(L+1))$、構築領域 $O(N^2\log(L+1))$、費用クエリ $O(N+N^2\log(K+1))$、復元追加 $O(K)$。
$N,M$ は頂点数・辺数、$L$ は前処理する最大辺数、$K$ は問い合わせ辺数です。復元付き照会では、中継情報を保持する一時領域も $O(N\log(K+1)+K)$ 使います。[CSES: Graph Paths II](https://cses.fi/problemset/task/1724) の最小費用問い合わせに対応します。 C++20、AVX2 不要です。

2 の冪本の辺を使う最小費用の表を min-plus 積で倍化し、問い合わせ本数の 2 進展開に従って連結する。復元では、各表の中継頂点をたどって入力辺 ID を得る。

```cpp
#include "daily/graph/ExactLengthWalk.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ExactWalkArc> arcs{ {0, 1, 4}, {1, 1, -2} };
    const ExactLengthWalkIndex index(2, arcs, 4);
    const auto route = index.walk(0, 1, 3);
    assert(route && route->cost == 0 && route->edges.size() == 3);
}
```
