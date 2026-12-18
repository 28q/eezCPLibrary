---
title: 最少本数の辺で強連結化
documentation_of: ../../daily/graph/StrongConnectivityAugmentation.hpp
---

有向グラフに対し、強連結にするために必要な追加辺の最少本数と、その本数を実現する向き付き辺を求める。

頂点番号は $0$ 始まり。自己ループ・平行辺を許します。
既に強連結な場合、または頂点がない場合、追加数は $0$ で辺の列は空です。

## API

- `minimum_strong_augmentation_size(graph)`: 追加辺の最少本数だけを返す。
- `augment_strong_connectivity(graph)`: 追加する有向辺を `(from,to)` の列で返す。
- 入力は有向隣接リスト。返す端点は縮約後の成分番号ではなく、元の頂点番号です。入力は変更しない。範囲外の端点は `std::out_of_range`、頂点数が `INT_MAX` を超える場合は `std::length_error`。

## 計算量

本数のみは時間・領域 $O(1+N+M)$。強連結成分が二つ以上なら、縮約 DAG の入次数 $0$ の頂点数を $S$、出次数 $0$ の頂点数を $T$ とすると、答えは $\max(S,T)$。
縮約 DAG で孤立する成分は、源と吸収点の両方に数える。縮約 DAG の頂点数 $C$ と辺数 $D$ に対し、構成の時間は $O(1+N+M+S(C+D))$、領域は $O(1+N+M)$。各源から到達できる未使用の吸収点を選び、選んだ対を環につなぐ。成分が二つ未満なら縮約後の探索は行わない。

```cpp
#include "daily/graph/StrongConnectivityAugmentation.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1},{2},{} };
    return eez::daily::augment_strong_connectivity(g) != std::vector<std::pair<int,int>>{ {2,0} };
}
```
