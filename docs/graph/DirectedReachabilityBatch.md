---
title: 有向グラフの到達可能性を一括判定
documentation_of: ../../daily/graph/DirectedReachabilityBatch.hpp
---

有向グラフと頂点対の列に対し、各対の第一頂点から第二頂点へ到達できるかを求める。

頂点番号は 0 始まり。長さ 0 のパスを認める。閉路・自己ループ・並行辺も扱う。

## API

`directed_reachability_batch(graph, queries)` の入力は有向隣接リストと `(from,to)` の列。返り値は入力順の真偽値。

## 計算量

二頂点が異なる強連結成分にある有効な照会に対し、異なる始点成分数と終点成分数の小さい方を $U$ とする。時間 $O(N+M+Q+(N+M)\lceil U/64\rceil)$、領域 $O(N+M+Q)$。縮約 DAG 上で片側を最大 64 個ずつビットで表し、必要な方向に伝播する。全組の到達可能性行列は持たない。

```cpp
#include "daily/graph/DirectedReachabilityBatch.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1},{0,2},{} };
    std::vector<std::pair<int,int>> q={ {0,2},{2,0},{1,1} };
    return eez::daily::directed_reachability_batch(g,q) != std::vector<bool>{true,false,true};
}
```
