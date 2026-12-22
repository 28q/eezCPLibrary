---
title: カクタス上の凸費用フロー
documentation_of: ../../daily/graph/CactusConvexFlow.hpp
---

各頂点の供給量、各辺の流量上下限と凸区分線形費用が与えられる。すべての流量制約を満たす整数フローのうち、費用が最小のものを求める。
グラフはカクタス森に限ります。橋・孤立点・平行2辺の閉路を許します。

## API

- `cactus_convex_flow(supply, edges)`：頂点ごとの `supply[v]` は
  流出 − 流入です。各 `CactusFlowEdge{u,v,lower,upper,left_slope,hinges}`
  の正の流量は u→v を表します。負の供給・流量を許します。
- `CactusFlowHinge{at,jump}`：整数 `at` の右側で傾きを `jump` 増やします。
  `at` は非減少順（同じ値も可）、`jump` は非負。
  費用は流量 $0$ で $0$ に正規化する。初期傾き $s$ と折点 $(a_i,j_i)$ に対し、流量 $f$ の費用は $sf+\sum_i j_i(\max(0,f-a_i)-\max(0,-a_i))$。容量下限での費用を $0$ にするわけではない。
  最初と最後の傾きは ±2^30 の範囲に制限します。
- 成功は `CactusFlowSolution{cost,flow}`。
  `cost` は符号付き128ビット、`flow` は入力順の符号付き64ビットです。
- 不能は `CactusFlowFailure{kind,first,second,discrepancy}`。
  `component_balance` は連結成分の頂点と供給和、
  `bridge_bound` は橋の辺IDと必要流量（いずれも `second=-1`）。
  `cycle_bounds` は閉路方向の共通流量の下限・上限を与える2辺のIDと正の差です。
  その2辺を削除すると得られるカットの供給和は、2辺の許容流量で実現できません。
- 逆転した上下限、不正な傾き、自己ループ、カクタスでないグラフは例外です。
  範囲外の端点は `std::out_of_range`。頂点数と辺数はそれぞれ `INT_MAX` 以下。空グラフは費用 $0$・空の流量列。

各閉路の辺を1本除いた森で基準流量を求めます。残る自由度は閉路ごとの循環だけです。
閉路ごとに容量の共通部分を取り、費用の傾きが負でなくなる最初の点を選びます。
時間 $O(N+M+K+\sum_{b:\,K_b\ge2} K_b\log K_b)$、領域 $O(N+M+K)$。$K$ は全折点数、$K_b$ は閉路 $b$ の折点数。橋の折点を含む全 $K$ 項は検査・費用計算に使い、ソートは閉路内の候補だけ。

```cpp
#include <cassert>
#include "daily/graph/CactusConvexFlow.hpp"

int main() {
    using namespace eez::daily;
    const std::int64_t supply[] = {3,-3};
    const CactusFlowHinge price[] = { {1,10} };
    const CactusFlowEdge edges[] = { {0,1,0,3,1,price}, {0,1,0,3,2,{}} };
    const auto answer = std::get<CactusFlowSolution>(cactus_convex_flow(supply,edges));
    assert(answer.cost==5 && answer.flow[0]==1 && answer.flow[1]==2);
}
```
