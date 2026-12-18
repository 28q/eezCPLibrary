---
title: 次数列からの単純グラフ構成
documentation_of: ../../daily/graph/GraphDegreeRealization.hpp
---

各頂点の次数を指定した整数列に対し、指定通りの次数を持つ単純無向グラフが存在するか判定し、一つ構成する。

頂点番号は 0 始まり。自己ループや平行辺を使わない。連結性は条件に含まない。

## API

`realize_graph_degrees(degrees)`: 頂点 $v$ の次数を `degrees[v]` で指定する。
条件を満たす `(u,v)` の辺列を返し、実現不可能なら空の `std::optional` を返す。空の次数列には空グラフが対応する。

## 計算量

頂点数 $N$、次数の和 $S$ として、時間 $O((N+S)\log(2+N))$、領域 $O(N+S)$。
残り次数の最大の頂点を、残り次数が大きい他の頂点から順に結ぶ Havel–Hakimi 法を使う。

```cpp
#include "daily/graph/GraphDegreeRealization.hpp"
int main() {
    std::vector<int> d{2,2,2,0};
    auto r=eez::daily::realize_graph_degrees(d);
    return !(r && r->size()==3);
}
```
