---
title: 無向グラフの強連結な向き付け
documentation_of: ../../daily/graph/StrongOrientation.hpp
---

無向多重グラフに対し、全ての辺に向きを付けて強連結になる向き付けを求める。

自己ループ・並行辺を許す。空グラフと単頂点グラフも扱う。頂点番号は 0 始まり。

## API

`strong_orientation(n, edges)` は辺入力順の有向辺列を `optional` で返す。非連結、または橋がある場合は `nullopt`。負の頂点数や範囲外の辺端点は `nullopt` ではなく、それぞれ `std::invalid_argument`・`std::out_of_range`。
空グラフは成功を表す空の辺列を返す（nullopt とは異なる）。自己ループは向き付け後も自己ループ。辺の順序や重複は保存する。

## 計算量

時間・領域ともに $O(N+M)$。Lowlink で橋と連結性を判定し、DFS 木の辺は親から子へ、残りは子孫から祖先へ向ける。

```cpp
#include "daily/graph/StrongOrientation.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1},{1,2},{2,0}};
    auto v = eez::daily::strong_orientation(3,e);
    return !(v && v->size()==e.size());
}
```
