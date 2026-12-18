---
title: 頂点ごとの有向最短閉路 (DirectedShortestCycles)
documentation_of: ../../daily/graph/DirectedShortestCycles.hpp
---

非負重み付き有向グラフが与えられる。各頂点から一本以上の辺を通って同じ頂点に戻る経路の最小費用を求める。

## 問題例

各町から出発し、一方通行の辺を使って元の町に戻る最短の経路を求める。自己ループ一本でもよい。[ABC191 E](https://atcoder.jp/contests/abc191/tasks/abc191_e) の形式。

## API

- `DirectedShortestCycles(n,arcs)`: 非負費用の有向辺 `DirectedCycleArc{from,to,cost}` から構築する。自己ループと多重辺を入力できる。
- `through(v)`: 最小費用と閉路をたどる入力順の辺 ID 列を返す。閉路がなければ `nullopt`。始点を除いて同じ頂点を二度通らない。
- `costs()`: 各頂点を通る最小閉路の費用を頂点順に返す。閉路のない頂点の費用は `nullopt`。閉路が存在して最小費用が `long long` に収まらない場合は、`through`・`costs` とも `std::overflow_error`。

## 計算量

構築 $O(N+M)$、一頂点 $O((N_C+M_C)\log(M_C+2))$、全頂点 $O(N+\sum_C N_C(N_C+M_C)\log(M_C+2))$、領域 $O(N+M)$。
$N,M$ はグラフ全体、$N_C,M_C$ は頂点が属する強連結成分内の頂点数・辺数です。 C++20、AVX2 不要です。

同じ強連結成分内に自分へ入る辺がなければ、`through` は定数時間で `nullopt`。強連結成分の外へ出ると元の頂点には戻れない。成分内だけで Dijkstra 法を実行し、始点へ入る最後の辺を選ぶ。

```cpp
#include "daily/graph/DirectedShortestCycles.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DirectedCycleArc> arcs{ {0,1,2}, {1,0,3}, {1,1,1}, {2,0,2} };
        const DirectedShortestCycles x(3,arcs);
        assert(x.through(0)->cost == 5 && x.through(1)->cost == 1 && !x.through(2));
}
```
