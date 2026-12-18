---
title: 最少本数の辺で強連結化
documentation_of: ../../daily/graph/StrongConnectivityAugmentation.hpp
---

有向グラフに対し、強連結にするために必要な追加辺の最少本数と、その本数を実現する向き付き辺を求める。

頂点番号は 0 始まり。既に強連結な場合、または頂点がない場合は追加辺を返さない。

## API

- `minimum_strong_augmentation_size(graph)`: 追加辺の最少本数だけを返す。
- `augment_strong_connectivity(graph)`: 追加する有向辺を `(from,to)` の列で返す。
- 入力は有向隣接リスト。

## 計算量

本数は時間・領域 $O(N+M)$。構成も含める場合、縮約 DAG の入次数 0 の頂点数を $S$ として時間 $O(S(N+M)+N+M)$、領域 $O(N+M)$。縮約 DAG の源から到達できる未使用の吸収点を貪欲に選ぶ。選んだ対を環につなげ、残りの源・吸収点をそれぞれ接続する。

```cpp
#include "daily/graph/StrongConnectivityAugmentation.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1},{2},{} };
    return eez::daily::augment_strong_connectivity(g) != std::vector<std::pair<int,int>>{ {2,0} };
}
```
