---
title: 少数端点の最小重み T-join (SmallTerminalTJoin)
documentation_of: ../../daily/graph/SmallTerminalTJoin.hpp
---

非負重み付き無向グラフと頂点集合 $T$ が与えられる。次数が奇数になる頂点集合がちょうど $T$ である辺部分集合の最小重みを求める。

## 問題例

奇数次数の頂点を少数だけ指定して、必要な接続辺を最小費用で選ぶ。無向の中国人郵便配達問題で、追加で通る辺を求めるときにも使える。

## API

- `minimum_small_terminal_t_join(n,edges,terminals)`: `TJoinEdge{u,v,weight}` の列と、重複しない端点集合を渡す。
- 最小解があれば `TJoinResult{weight, edges}`。辺 ID は入力順、同じ辺を二度返さない。
- いずれかの連結成分で端点数が奇数なら解はなく `nullopt`（全端点数が偶数でも不足）。端点が空なら重み 0 の空集合。ただしその場合も入力辺を検査する。
- 端点数は 22 以下、辺重みは非負で総和が `int64_t` に収まること。平行辺は別々の ID。自己ループを許すが、次数偶奇に影響せず最適値に不要なので採用しない。入力費用の総和には含む。
- 一般の重み付き完全マッチングではなく、端点が少ない入力向けの部分集合 DP。重み付き移動順や重複する辺の経路でなく、対称差を取った辺部分集合を返す。

## 計算量

時間 $O((K+1)(N+M)\log(M+2)+K2^K)$、領域 $O(N+M+2^K)$。
$N$ は頂点数、$M$ は辺数、$K=|T|$ は端点数です。 C++20、AVX2 不要です。

端点間の最短距離で完全ペアリングを最小化し、各最短路に含まれる辺の対称差を取る。任意の T-join は端点ペア間の道と閉路に分解できるため、非負重みではこれで最適になる。

```cpp
#include "daily/graph/SmallTerminalTJoin.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TJoinEdge> e{ {0, 1, 1}, {1, 2, 1}, {0, 2, 4} };
    const std::vector<int> t{0, 2};
    const auto result = minimum_small_terminal_t_join(3, e, t);
    assert(result && result->weight == 2 && result->edges.size() == 2);
}
```
