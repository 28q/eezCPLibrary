---
title: 固定終点最短路（距離・辺数・頂点列・辺 ID 列の辞書順）
documentation_of: ../../daily/graph/CanonicalShortestRoutes.hpp
---

非負重み付き有向多重グラフと固定した終点に対し、指定した始点からの経路を求める。
優先順位は、重み和、辺数、頂点列の辞書順、入力辺番号列の辞書順です。

自己ループ、並行辺、重み 0 の辺を許す。距離は符号なし 64 ビットに収まる路だけを扱います。上限ちょうどは有効です。最短路の辺数を最小にすることで閉路を含まない。

## 問題例

固定終点への最短経路のうち最少辺数、さらに頂点列・入力辺 ID 列の辞書順が最小の経路を求める。

## API

`CanonicalShortestRoutes(n, edges, target)`。辺型は `CanonicalRouteArc{from,to,weight}`。重みの型は `uint64_t`。範囲外の頂点 ID は構築・照会ともに `std::out_of_range`。
- `metric(source)`：距離 `weight` と辺数 `hops`。
- `route(source)`：上の指標 `metric`、頂点列 `vertices`、入力の辺番号列 `edges`。
- 符号なし 64 ビットに収まる経路がなければ、どちらも `nullopt`。
  始点が終点自身なら距離・辺数は $0$、頂点列はその一点だけになります。

## 計算量

構築時間 $O(N+M\log M)$、領域 $O(N+M)$。指標の照会は $O(1)$。経路復元は返す頂点数 $L$ に対し $O(L)$、経路がなければ $O(1)$。逆辺で距離・辺数を順に最適化し、値が一致する進行先で辞書順最小のものを選ぶ。辺数が $1$以下なら、その整列費用は入力走査に含まれる。

```cpp
#include "daily/graph/CanonicalShortestRoutes.hpp"
int main() {
    std::vector<eez::daily::CanonicalRouteArc> e={ {0,1,0},{1,2,3},{0,2,3} };
    eez::daily::CanonicalShortestRoutes x(3,e,2);
    auto p=x.route(0);
    return !(p && p->metric.hops==1 && p->edges.front()==2);
}
```
