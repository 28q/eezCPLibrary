---
title: 短い順に K 本の頂点単純パス
documentation_of: ../../daily/graph/KShortestSimplePaths.hpp
---

非負重み付き有向多重グラフと始点・終点に対し、重み和が小さい順に頂点を重複しないパスを最大 K 本求める。

平行辺は入力辺番号で区別します。同距離の順序は未規定です。
重み和が符号付き 64 ビットに収まるパスだけを列挙し、候補が足りなければ $K$ 本未満になります。
$K>0$ で始点と終点が同じなら、重み $0$・頂点一つ・辺なしのパスだけを返します。

## API

`k_shortest_simple_paths(n, edges, source, target, k)`。辺型は `SimplePathEdge{from,to,weight}`。出力はパスごとの `weight`、`vertices`、`edges`（$0$ 始まりの入力辺番号）。
$K=0$ でも入力を検査した上で空列を返します。頂点数が負か、負重みがあれば `std::invalid_argument`。範囲外の頂点 ID は `std::out_of_range`。

## 計算量

Yen 法を用いる。$K\ge1$ とし、時間 $O(KN((N+M)\log(N+M+2)+N\log(KN+2)+K))$、領域 $O(N+M+KN^2)$。必要な出力数が小さいとき向けです。
$K=0$ では入力検査に時間・領域 $O(N+M)$。最後に採用した経路の各接頭辞で、既出経路への分岐と過去の頂点を禁止した最短路を候補に加える。

```cpp
#include "daily/graph/KShortestSimplePaths.hpp"
int main() {
    std::vector<eez::daily::SimplePathEdge> e={ {0,1,1},{1,2,1},{0,2,3} };
    auto paths=eez::daily::k_shortest_simple_paths(3,e,0,2,2);
    return !(paths.size()==2 && paths[0].weight==2 && paths[1].weight==3);
}
```
