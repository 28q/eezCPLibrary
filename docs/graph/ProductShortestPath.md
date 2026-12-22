---
title: 状態制約付き最短経路
documentation_of: ../../daily/graph/ProductShortestPath.hpp
---

非負重みとラベルの付いた有向グラフ、有限状態機械、始点・終点に対し、終点で受理される最小費用の移動を求める。

状態番号は 0 始まり。辺を通るたびにラベルで状態を一回更新する。元の頂点を複数回通れる。符号付き64ビットに収まる費用だけを扱う。

## API

`product_shortest_path(graph, K, source, initial, target, transition, accept)`。
- 辺型は `ProductPathArc{to,weight,label}`。
- `transition(state,label)` は $0$ 以上 $K$ 未満の遷移後状態、または遷移禁止を表す `-1`。
  実際に呼ばれた遷移がそれ以外を返すと `std::out_of_range`。
- `accept(state)` は終点で受理するかを返す。両関数は同じ入力に同じ結果を返すこと。`accept` は終点の状態にだけ呼ぶ。探索しない状態の遷移結果は検査しない。
- 結果は `distance, vertices, states, edge_slots` を含む `optional`。
  `states[i]` は `vertices[i]` に到着した時点の状態。`edge_slots[i]` は `graph[vertices[i]]` 内での辺の位置です。
  頂点列と状態列の長さは同じで、辺の位置列はそれより一つ短い。表現可能な受理経路がなければ `nullopt`。始点が終点で初期状態を受理する場合、移動しない費用 $0$ の経路も候補です。

## 計算量

頂点数 $N$、入力辺数 $M$、状態数 $K$、探索中に遷移を実際に評価した辺の延べ数 $A$ とする。コールバックを定数時間とすると、時間 $O(KN+M+A\log(KN))$（$A\le KM$、$KN=1$ なら $O(M+1)$）、追加領域 $O(KN)$。
早期に受理する場合でも入力の全辺を検査し、状態配列を確保する。状態付き頂点を添字とする Dijkstra 法を用い、辺を適宜展開する。優先度付きキューは状態付き頂点につき一要素だけ保持する。

```cpp
#include "daily/graph/ProductShortestPath.hpp"
int main() {
    using A=eez::daily::ProductPathArc;
    std::vector<std::vector<A>> g={ { {1,1,0},{1,2,1} },{} };
    auto p=eez::daily::product_shortest_path(g,2,0,0,1,
        [](int s,int label){return s^label;},[](int s){return s==1;});
    return !(p && p->distance==2 && p->edge_slots.front()==1);
}
```
