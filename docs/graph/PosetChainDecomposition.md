---
title: DAG 到達順序の鎖分割と反鎖
documentation_of: ../../daily/graph/PosetChainDecomposition.hpp
---

有向非巡回グラフに対し、到達関係で比較可能な頂点列への最小本数の分割と、比較不能な頂点の最大集合を求める。

鎖の隣り合う頂点間には経路があればよく、直接辺は不要。経路は返さない。
鎖の要素は重複しないが、比較を証明する元グラフ上の経路どうしは重なってよい。

## API

`decompose_reachability_poset(n, edges)` に有向辺を渡す。
- `chains`: 互いに頂点素な鎖の列。全頂点がちょうど一度だけ現れる。
- `maximum_antichain`: どちら向きにも到達できない頂点の、最大サイズの集合。

空グラフでは両方空。負の頂点数・閉路は std::invalid_argument、範囲外の端点は std::out_of_range。
鎖数と反鎖の大きさは一致する（Dilworth の定理）。反鎖の頂点列は昇順。鎖は始点の頂点 ID 昇順で、各鎖の内部は到達する向きに並びます。
内部の二部マッチングでは、頂点数は `INT_MAX` 未満、到達可能な異頂点の順序付き対の数は `INT_MAX` 以下であることが必要です。

## 計算量

DAG の到達閉包を作り、比較可能な順序付けを左右のコピー間の辺として最大マッチングを解く。元の頂点数を $N$、辺数を $M$、異なる頂点の到達可能な順序付き対数を $C$ として時間 $O(M\log M+N^2+M\lceil N/64\rceil+C\sqrt N)$、領域 $O(M+C+N\lceil N/64\rceil)$。二部グラフの最小頂点被覆から最大反鎖も得る。辺数 $1$ 以下の整列費用は到達閉包の計算に含まれる。空グラフの処理は定数。

```cpp
#include "daily/graph/PosetChainDecomposition.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,2},{1,2},{2,3},{2,4} };
    auto ans=eez::daily::decompose_reachability_poset(5,e);
    return !(ans.chains.size()==2 && ans.maximum_antichain.size()==2);
}
```
