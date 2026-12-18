---
title: 有向グラフの到達可能性を一括判定
documentation_of: ../../daily/graph/DirectedReachabilityBatch.hpp
---

有向グラフと頂点対の列に対し、各対の第一頂点から第二頂点へ到達できるかを求める。

頂点番号は 0 始まり。長さ 0 のパスを認める。閉路・自己ループ・並行辺も扱う。

## API

`directed_reachability_batch(graph, queries)` の入力は有向隣接リストと `(from,to)` の列。返り値は `vector<bool>` で照会の入力順。範囲外の端点は `std::out_of_range`。照会が空でも辺端点は検査します。この場合、強連結成分分解は行わず、追加領域は $O(1)$。

## 計算量

縮約 DAG の位相順で、始点の成分が終点の成分より前にある照会だけを集めます。
その異なる始点成分数と終点成分数の小さい方を $U$ とします。同じ成分なら真、逆の順なら偽と判定済みです。縮約 DAG の成分数を $C$、重複除去後の辺数を $D$ として、時間 $O(N+M+Q+(C+D)\lceil U/64\rceil)$、領域 $O(N+M+Q)$。縮約 DAG 上で片側を最大 64 個ずつビットで表し、必要な方向に伝播する。全組の到達可能性行列は持たない。

```cpp
#include "daily/graph/DirectedReachabilityBatch.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1},{0,2},{} };
    std::vector<std::pair<int,int>> q={ {0,2},{2,0},{1,1} };
    return eez::daily::directed_reachability_batch(g,q) != std::vector<bool>{true,false,true};
}
```
