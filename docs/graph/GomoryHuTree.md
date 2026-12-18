---
title: 無向グラフの全頂点対最小カット
documentation_of: ../../daily/graph/GomoryHuTree.hpp
---

容量付き無向グラフに対し、任意の相異なる二頂点を分離する最小カット値と分離集合を求める。

容量は非負。自己ループを除く入力容量の総和は符号付き64ビットに収まること（超過は `std::overflow_error`）。
平行辺を許し、自己ループは非負容量と端点を検査した後で無視する。非連結な頂点対の値は 0。

## 問題例

道路ごとに遮断容量がある。指定した都市の組ごとに分離の最小費用と、分離後に片側へ残る都市を求める。

## API

`GomoryHuTree(n, edges)` に `UndirectedCutEdge{u,v,capacity}` の列を渡す。
- `cut_value(a,b)`: 最小カット値。
- `source_side(a,b)`: 最小カットの $a$ 側の頂点集合を真偽値列で返す。
- `tree_edges()`: カット木の辺列への const 参照。入力辺の部分集合ではない。$N>0$ なら、元のグラフが非連結でも $N-1$ 辺（重み 0 の辺を含み得る）。
- 有効な同一頂点を指定すると値・集合ともに `nullopt`。範囲外の頂点は `std::out_of_range`。

## 計算量

前処理で最大流を $\max(N-1,0)$ 回解く。Dinic の一般上界で時間 $O(N^3M+N^2+N\log N)$、領域 $O(M+N\log N)$。値の照会は $O(\log N)$、分離集合の復元は $O(N)$。カット木上の二頂点間の最小重み辺が答えに対応する。

```cpp
#include "daily/graph/GomoryHuTree.hpp"
int main() {
    std::vector<eez::daily::UndirectedCutEdge> e={ {0,1,3},{1,2,2} };
    eez::daily::GomoryHuTree t(3,e);
    auto side=t.source_side(0,2);
    return !(t.cut_value(0,2)==2 && side && (*side)[0] && !(*side)[2]);
}
```
