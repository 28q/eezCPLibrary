---
title: 重み付き単閉路グラフの直径 (UnicyclicGraphDiameter)
documentation_of: ../../daily/graph/UnicyclicGraphDiameter.hpp
---

非負長さ付きの連結無向グラフに閉路が一つだけある。頂点間の最短距離の最大値と、それを達成する最短経路を求める。

## 問題例

木に道路を一本だけ追加したネットワークで、どの二地点が最短経路でも最も遠いかを、全点対最短路を作らずに求める。

## API

- `unicyclic_graph_diameter(n,edges)`: `TreeLengthEdge{u,v,length}` の列。頂点数と辺数が等しい連結無向グラフ。
- `distance`: 最大の最短距離。`from`・`to`: それを達成する頂点 ID を昇順で返す。距離が同じなら組が辞書順最小。自己距離も候補なので、全頂点間の距離が $0$ なら $(0,0)$。
- `vertices`・`edges`: 元の頂点 ID と入力辺 ID の順序付き最短経路。元と終点が同じ場合、頂点一つと辺なしの経路。
- 長さは非負で、**全辺**の長さの総和が `int64_t` を超えると `std::overflow_error`。自己ループ一つの閉路、平行二辺の閉路、長さ $0$ も扱う。
- 最長単純路ではなく、あくまで最短距離を全頂点対で最大化する。

## 計算量

時間 $O(N)$、領域 $O(N)$。
$N$ は頂点数です。付属木をまたぐ経路では、両木の高さに閉路上の短い方の弧の長さを加えます。 C++20、AVX2 不要です。

葉を順に削って閉路と各付属木の高さ・直径を得る。閉路を二周分に並べ、周長の半分以内の端点対を単調 deque で比較する。

```cpp
#include "daily/graph/UnicyclicGraphDiameter.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeLengthEdge> edges{ {0, 1, 4}, {1, 2, 2}, {2, 0, 3}, {2, 3, 7} };
    const auto answer = unicyclic_graph_diameter(4, edges);
    assert(answer.distance == 10 && answer.from == 0 && answer.to == 3);
}
```
