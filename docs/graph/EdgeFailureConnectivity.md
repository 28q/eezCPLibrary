---
title: 辺を一本除いたときの連結性
documentation_of: ../../daily/graph/EdgeFailureConnectivity.hpp
---

無向多重グラフと辺の除去質問に対し、指定した辺一本を消した後の二頂点の連結性を求める。

自己ループ・並行辺を許す。各質問は独立で、元のグラフを変更しない。頂点番号・辺番号は 0 始まり。

## API

`EdgeFailureConnectivity(n, edges)` に無向辺の頂点対を渡す。
- `connected_without(u,v,edge)`: 辺除去後の連結性。
- `components_without(edge)`: 辺除去後の連結成分数。
- `is_bridge(edge), components()`: 辺が橋かどうか、元の連結成分数。

## 計算量

前処理時間・領域 $O(N+M)$、一質問 $O(1)$。辺二重連結成分を縮約し、橋の片側を DFS の連続区間で表す。

```cpp
#include "daily/graph/EdgeFailureConnectivity.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{1,2} };
    eez::daily::EdgeFailureConnectivity index(3,e);
    return index.connected_without(0,2,0) || !index.connected_without(0,2,1);
}
```
