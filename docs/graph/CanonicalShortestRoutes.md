---
title: 同値規則つきの固定終点最短路
documentation_of: ../../daily/graph/CanonicalShortestRoutes.hpp
---

非負重み付き有向多重グラフと固定した終点に対し、各始点からの最短路のうち、辺数を最小にし、さらに頂点列・辺番号列の辞書順で最小の路を求める。

自己ループ、並行辺、重み 0 の辺を許す。距離は符号なし64ビットに収まる路だけを扱う。最短路の辺数を最小にすることで閉路を含まない。

## 問題例

各駅から一つの目的地へ、料金が最小で乗換回数も最小、同点なら停車駅番号順で最小の経路を求める。

## API

`CanonicalShortestRoutes(n, edges, target)`。辺型は `CanonicalRouteArc{from,to,weight}`。
- `metric(source)`: 距離と辺数を取得する。
- `route(source)`: 同じ指標と頂点列・入力辺番号列を復元する。
- どちらも到達不能なら `nullopt`。

## 計算量

構築時間 $O(N+M\log(M+2))$、領域 $O(N+M)$。指標の照会は $O(1)$、路復元は出力長に比例。逆辺で距離・辺数を順に最適化し、値が一致する進行先で辞書順最小のものを選ぶ。

```cpp
#include "daily/graph/CanonicalShortestRoutes.hpp"
int main() {
    std::vector<eez::daily::CanonicalRouteArc> e={ {0,1,0},{1,2,3},{0,2,3} };
    eez::daily::CanonicalShortestRoutes x(3,e,2);
    auto p=x.route(0);
    return !(p && p->metric.hops==1 && p->edges.front()==2);
}
```
