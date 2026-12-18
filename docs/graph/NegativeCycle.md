---
title: 負閉路の復元
documentation_of: ../../daily/graph/NegativeCycle.hpp
---

重み付き有向グラフに対し、全頂点を対象として重み和が負の有向閉路を一本求める。最小重みの閉路や辺数最小の閉路を求めるわけではない。

自己ループ・並行辺を許し、頂点番号は 0 始まり。始点は指定しない。ベルマン–フォード法の緩和候補が符号付き64ビットの下限を下回ると、負閉路の有無にかかわらず例外。
例えば重みが最小値と $-1$ の二辺をたどる DAG でも起こる。

## API

`find_negative_cycle(n, edges)` の辺型は `BellmanFordEdge{from,to,cost}`。負閉路がなければ `nullopt`。重みが非負の閉路の有無は問わない。空グラフでも `nullopt`。負の頂点数は `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`（緩和の前に全辺の端点を検査する）。
- `vertices`: 始点と終点が同じ閉路の頂点列。
- `edges`: 入力辺 ID 列。第 $i$ 辺は頂点列の第 $i$ 頂点から第 $i+1$ 頂点へ向かう。
  頂点列は辺列より 1 要素長い。負の自己ループは辺 1 本、同じ頂点 2 個になる。
- 負側の緩和が範囲外なら `std::overflow_error`。

## 計算量

最悪時間 $O(NM+N+1)$、追加領域 $O(N+1)$。辺を一巡して一度も更新がなければその時点で終了する。仮想始点を設け、$N$ 回目の緩和で更新した頂点から先行辺を遡って閉路を抽出する。

```cpp
#include "daily/graph/NegativeCycle.hpp"
int main() {
    std::vector<eez::daily::BellmanFordEdge> e = { {1,2,-2},{2,1,1}};
    auto c = eez::daily::find_negative_cycle(3,e);
    return !(c && c->edges.size()==2 && c->vertices.front()==c->vertices.back());
}
```
