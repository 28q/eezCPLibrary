---
title: 橋・関節点・二辺連結成分
documentation_of: ../../daily/graph/Lowlink.hpp
---

無向グラフに対し、削除すると連結成分数が増える辺と頂点、および橋をすべて除いたあとの連結成分を求める。

孤立点・非連結グラフ・平行辺・自己ループを扱う。頂点と入力辺の番号は 0 始まり。

## API

`Lowlink(n, edges)` の結果フィールド:

- `is_bridge[i]`、`articulation[v]`: 辺 $i$ が橋か、頂点 $v$ が関節点か。
- `component[v]`、`groups[c]`: 頂点 $v$ が属する二辺連結成分の番号と、成分 $c$ の頂点列。
- `bridge_forest`: 橋だけを残し、各成分を縮約した森の辺列。`from_component, to_component, edge_id` をもつ。
- `order[v]`、`low[v]`: 深さ優先探索の発見順と、部分木内を進んでから後退辺を高々 1 本通って戻れる最小発見順。

成分内の頂点順は任意。橋森の辺は入力順。頂点二重連結成分が必要なら `BlockCutForest` を使う。

## 計算量

頂点数 $N$、辺数 $M$ として、構築時間・領域ともに $O(N+M)$。
深さ優先探索は再帰せず、直前の頂点ではなく直前の辺を飛ばすので、平行辺があっても判定できる。

```cpp
#include "daily/graph/Lowlink.hpp"
int main() {
    std::vector<std::pair<int,int>> edges = { {0, 1}, {0, 1}, {1, 2} };
    eez::daily::Lowlink g(3, edges);
    return !(g.is_bridge[2] && !g.is_bridge[0] && g.articulation[1] && g.groups.size() == 2);
}
```
