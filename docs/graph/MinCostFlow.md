---
title: 最小費用流・費用の折れ線
documentation_of: ../../daily/graph/MinCostFlow.hpp
---

各辺に容量と単位費用をもつ有向グラフに対し、始点から終点へ指定量まで流し、達成できる最大流量と、その流量での最小費用を求める。

頂点は 0 始まり。容量は非負、単位費用は負でもよいが `LLONG_MIN` は不可。
正の残余容量を持つ辺のグラフでは、始点から到達できない成分も含めて負閉路を許しません。
一般の負閉路を含む最小費用循環とは異なります。

## API

- `MinCostFlow(n)`、`add_edge(u,v,cap,cost)`: 有向辺を追加し、入力辺番号を返す。
- `flow(s,t,limit)`: 現在の残余グラフで上限まで追加し、増分の `flow,cost` を返す。ちょうど `limit` 流したい場合は、返った流量が `limit` か確認する。
- `slope(s,t,limit)`：この呼び出しでの流量・費用の増分を、$(0,0)$ から始まる折れ線で返します。
  限界費用が同じ連続区間は一つにまとめます。`flow` は同じ処理を行い、その末尾の点だけを返します。
- `edge(i)`: 辺の `from,to,capacity,flow,cost`。 `edge_count()` は入力辺数。

始点・終点は異なり、`limit` は非負でなければなりません。`limit=0` なら始点・終点を検査したうえで、流量・費用ともに $0$ を返します。負閉路の検査や流量の変更は行いません。
`flow` と `slope` はどちらも残余グラフを更新し、同じ始点・終点で続けて追加できます。負閉路を検出すると `std::invalid_argument`、中間演算が符号付き 64 ビットに収まらなければ `std::overflow_error`。例外が発生する前に完了した増分は残る。

## 計算量

頂点数 $N$、辺数 $M$、増加パスの回数 $A$、折れ線の点数 $K$ とする。負費用の残余辺がある場合、初期ポテンシャルの最悪計算量は $O(NM+N)$。以降は Dijkstra 法で $O((A+1)(N+M)\log(2+M))$、領域は $O(N+M+K)$。`flow` も内部で折れ線を構築するため、同じ領域上界です。

```cpp
#include "daily/graph/MinCostFlow.hpp"
int main() {
    eez::daily::MinCostFlow g(3);
    g.add_edge(0,1,2,-1);
    g.add_edge(1,2,2,3);
    g.add_edge(0,2,1,6);
    auto r=g.flow(0,2,3);
    return !(r.flow==3 && r.cost==10);
}
```
