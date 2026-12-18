---
title: 資源制約付き経路のパレート最短路
documentation_of: ../../daily/graph/ParetoShortestPaths.hpp
---

有向グラフ、始点、資源使用量の上限に対し、各到達先で費用と資源使用量のどちらも改善できない経路の組を求める。

一辺の費用・資源は非負の符号なし64ビット整数。上限と型の範囲内の経路だけを扱う。同じ費用・資源の経路が複数あれば一つを保持する。

## 問題例

時間と通行料が付いた道路で、時間予算を変えたときの最安ルート、または時間と料金の両方の候補一覧を求める。

## API

`ParetoShortestPaths(n, edges, source, resource_limit)` に `ParetoPathEdge{from,to,resource,cost}` の列を渡す。
- `frontier(v)`: 資源昇順の非支配な `{resource,cost,handle}`。
- `best_with_budget(v,budget)`: 予算以内の最小費用の要素。なければ `nullopt`。
- `route(handle)`: 対応する頂点列と入力辺番号。

## 計算量

処理した辺遷移の数を $A$、採用したラベル総数を $R$ として時間 $O(N+M+(A+R)\log(R+2))$、領域 $O(N+M+R)$。予算照会は対数時間。非支配点数は最悪指数的だが、各頂点の資源上限まで全配列を確保する必要はない。

```cpp
#include "daily/graph/ParetoShortestPaths.hpp"
int main() {
    std::vector<eez::daily::ParetoPathEdge> e={ {0,1,1,9},{0,1,4,2} };
    eez::daily::ParetoShortestPaths p(2,e,0,4);
    return !(p.best_with_budget(1,3)->cost==9 && p.best_with_budget(1,4)->cost==2);
}
```
