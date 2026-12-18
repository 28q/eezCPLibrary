---
title: 上下限制約付きフローの実行可能性
documentation_of: ../../daily/graph/BoundedFlow.hpp
---

各有向辺の流量に下限と上限があるグラフに対し、頂点ごとの流出超過量を満たすフローが存在するか判定し、一つ復元する。

頂点番号は 0 始まり。下限・上限・収支は `long long` で、$0\leq\mathrm{lower}\leq\mathrm{upper}$。
自己ループと平行辺を許す。

## API

- `bounded_circulation(n,edges,net_out)`: `BoundedFlowEdge{from,to,lower,upper}` の列を渡す。`net_out[v]` は頂点 $v$ の流出量から流入量を引いたもの。空の列または省略時は全頂点で $0$。非空なら長さを $N$ とします。
- `bounded_flow(n,edges,s,t,value)`: $s$ から $t$ に非負の値 `value` を**ちょうど**流す条件。ほかの頂点の流出超過量は $0$。同じ始点・終点は指定できません。最大流量を探索する API ではありません。

どちらも各辺の流量を入力順に返し、不可能なら `std::nullopt`。
  流出超過量の総和が $0$ でなければ実現できません。頂点数 $0$ で辺もなければ、空の解を返します。自己ループの流量は頂点収支に寄与せず、復元では下限値になります。
下限を差し引く各段階の収支や、正負それぞれの不足流量の絶対値合計が `long long` に収まらない場合は `std::overflow_error`。

## 計算量

頂点数 $N$、辺数 $M$。補助始点・終点を追加した Dinic 法を一回実行するため、時間 $O(N^2(N+M))$、領域 $O(N+M)$（$N\geq 1$）。頂点数も辺数も $0$ なら時間・領域 $O(1)$。

```cpp
#include "daily/graph/BoundedFlow.hpp"
int main() {
    using namespace eez::daily;
    std::vector<BoundedFlowEdge> e = { {0,1,2,4}, {1,2,1,3} };
    auto f = bounded_flow(3,e,0,2,3);
    return !(f && (*f)[0]==3 && (*f)[1]==3);
}
```
