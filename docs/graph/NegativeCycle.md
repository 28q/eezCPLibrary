---
title: 負閉路の復元
documentation_of: ../../daily/graph/NegativeCycle.hpp
---

重み付き有向グラフに対し、全頂点を対象として重み和が負の有向閉路を一本求める。

自己ループ・並行辺を許し、頂点番号は 0 始まり。始点は指定しない。ベルマン–フォード法の途中の最小距離が符号付き64ビット範囲を下回る場合は例外を投げる。

## API

`find_negative_cycle(n, edges)` の辺型は `BellmanFordEdge{from,to,cost}`。閉路がなければ `nullopt`。
- `vertices`: 始点と終点が同じ閉路の頂点列。
- `edges`: 同じ順序の入力辺番号列。
- 負側の緩和が範囲外なら `std::overflow_error`。

## 計算量

時間 $O(NM+N)$、追加領域 $O(N)$。仮想始点を設け、$N$ 回目の緩和で更新した頂点から先行辺を遡って閉路を抽出する。

```cpp
#include "daily/graph/NegativeCycle.hpp"
int main() {
    std::vector<eez::daily::BellmanFordEdge> e = { {1,2,-2},{2,1,1}};
    auto c = eez::daily::find_negative_cycle(3,e);
    return !(c && c->edges.size()==2 && c->vertices.front()==c->vertices.back());
}
```
