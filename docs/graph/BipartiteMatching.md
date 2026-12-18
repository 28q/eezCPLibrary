---
title: 二部最大マッチング・最小頂点被覆
documentation_of: ../../daily/graph/BipartiteMatching.hpp
---

左右の頂点集合と辺の列に対し、辺数が最大のマッチングと、全辺の少なくとも一端を含む最小の頂点集合を求める。

左右の頂点番号はそれぞれ $0$ 始まりです。片側が空でも構いません。
平行辺を許し、辺番号は入力の添字です。最大化するのは辺数で、重み付きではありません。

## API

`bipartite_matching(nl,nr,edges)` に `(左,右)` の辺を渡す。返り値:

- `edge_ids`：最大マッチングを構成する入力辺の番号を、左端の頂点番号順に返します。
- `left_edge[u]`、`right_edge[v]`: マッチした辺の番号。対応する辺がない場合は `-1`。
- `left_cover`、`right_cover`: 最小頂点被覆に含まれる左右それぞれの頂点番号。どちらも頂点番号の昇順です。
  被覆の頂点総数は、マッチングの辺数に等しくなります。

負の頂点数は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。左頂点数が `INT_MAX` に達するか、辺数が `INT_MAX` を超える場合は `std::length_error`。

各辺が最大マッチングに使われ得るかまで調べるには `BipartiteMatchingAnalysis` を使う。

## 計算量

左右の総頂点数を $N$、辺数を $M$ とする。
Hopcroft–Karp 法で時間 $O((N+M)\sqrt{N})$、領域 $O(N+M)$。最大マッチング後の交互パス探索から、最小頂点被覆を得る。

```cpp
#include "daily/graph/BipartiteMatching.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,0}, {0,1}, {1,0} };
    auto r = eez::daily::bipartite_matching(2,2,e);
    return !(r.edge_ids.size()==2 && r.left_cover.size()+r.right_cover.size()==2);
}
```
