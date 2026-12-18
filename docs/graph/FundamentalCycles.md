---
title: 無向グラフの基本閉路基底
documentation_of: ../../daily/graph/FundamentalCycles.hpp
---

無向グラフに対し、辺集合の排他的論理和で全閉路を表す基底を求める。指定した基底要素を元の辺番号列に復元する。

頂点番号と辺番号は 0 始まり。非連結グラフ、平行辺、自己ループを許す。

## API

- `FundamentalCycles(n,edges)`: 無向辺 `(u,v)` の列を渡す。
- `basis_edges()`: 基底要素を一意に指定する非木辺番号の列。
- `is_tree_edge(e)`: 辺 $e$ が全域森に選ばれたか。
- `cycle(e)`: 非木辺 $e$ から始まる閉路の `vertices,edges`。先頭頂点を末尾に繰り返さない。
  頂点列と辺列は同じ長さ $L$ で、第 $i$ 辺は第 $i$ 頂点と第 $(i+1)\bmod L$ 頂点を結ぶ。
  先頭辺は $e$、先頭頂点はその入力辺の第 1 端点。無効な辺番号は std::out_of_range。木辺なら空の `std::optional`。

全域森に非木辺を一本足すと閉路が一つできる。この閉路集合は $\mathbb F_2$ 上で独立で、各頂点の次数が偶数のすべての辺集合を表す。
自己ループと平行辺の閉路は、それぞれ長さ 1 と 2 になる。

## 計算量

頂点数 $N$、辺数 $M$ として構築・領域 $O(N+M)$。閉路の長さ $L$ に対して復元 $O(L)$。

```cpp
#include "daily/graph/FundamentalCycles.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {2,0}, {2,2} };
    eez::daily::FundamentalCycles r(3,e);
    auto c=r.cycle(3);
    return !(r.basis_edges().size()==2 && c && c->edges.size()==1);
}
```
