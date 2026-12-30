---
title: 資源制約付き経路のパレート最短路
documentation_of: ../../daily/graph/ParetoShortestPaths.hpp
---

有向グラフ、始点、資源使用量の上限に対し、各到達先で非支配な $(\text{資源使用量},\text{費用})$ の組を求める。
資源と費用の両方が同じか小さく、少なくとも一方が真に小さい別の組があれば、その組は除く。

一辺の費用・資源は非負の符号なし64ビット整数。上限と型の範囲内の経路だけを扱う。同じ費用・資源の経路が複数あれば一つを保持する。始点では資源・費用とも $0$ の空経路が候補。上限・費用の `UINT64_MAX` ちょうどは有効。

## 問題例

各辺に二種類の非負コストがある有向グラフで、一方の総和の上限付きの最小費用、または両コストの非支配解集合を求める。

## API

`ParetoShortestPaths(n, edges, source, resource_limit)` に `ParetoPathEdge{from,to,resource,cost}` の列を渡す。
- `frontier(v)`：資源昇順・費用降順で非支配な `{resource,cost,handle}` のコピーを返します。到達できなければ空です。
- `best_with_budget(v,budget)`：予算以内で最小費用の要素。なければ `nullopt`。
  構築時の上限を超える予算を渡しても、それより多くの資源を使う経路は検索しません。
- `route(handle)`：返された同じインデックスのハンドルから、資源・費用と頂点列・入力辺番号列を復元する。範囲外のハンドルは `std::out_of_range`。別の索引から来た同じ整数は識別できないので使わない。

## 計算量

処理した辺遷移の数を $A$、採用したラベル総数を $R$ として構築時間 $O(N+M+(A+R)\log(R+2))$、構築時領域 $O(N+M+R)$、構築後の保持領域 $O(N+R)$。$R$ には最終的に支配されて前線から外れた採用済みラベルも含む。入力隣接リストは保存しない。頂点 $v$ の非支配点数を $F_v$ として、一覧は $O(F_v)$、予算照会は $O(\log(F_v+2))$。辺数 $L$ の経路復元は時間・追加領域とも $O(L)$。非支配点数は最悪指数的だが、各頂点の資源上限まで全配列を確保する必要はない。辺を含まない経路の復元は定数時間・領域。

```cpp
#include "daily/graph/ParetoShortestPaths.hpp"
int main() {
    std::vector<eez::daily::ParetoPathEdge> e={ {0,1,1,9},{0,1,4,2} };
    eez::daily::ParetoShortestPaths p(2,e,0,4);
    return !(p.best_with_budget(1,3)->cost==9 && p.best_with_budget(1,4)->cost==2);
}
```
