---
title: DAG 到達順序の鎖分割と反鎖
documentation_of: ../../daily/graph/PosetChainDecomposition.hpp
---

有向非巡回グラフに対し、到達関係で比較可能な頂点列への最小本数の分割と、比較不能な頂点の最大集合を求める。

鎖の隣り合う頂点間には経路があればよく、辺が直接つながっている必要はない。内部の経路は復元しない。他の鎖と経路が重なることも許される。

## API

`decompose_reachability_poset(n, edges)` に有向辺を渡す。
- `chains`: 互いに頂点素な鎖の列。全頂点がちょうど一度だけ現れる。
- `maximum_antichain`: どちら向きにも到達できない頂点の、最大サイズの集合。

## 計算量

DAG の到達閉包を作り、比較可能な順序付けを左右のコピー間の辺として最大マッチングを解く。厳密に比較可能な順序付き対の数を $C$ として時間 $O(M\log(M+2)+N^2+M\lceil N/64\rceil+(N+C)\sqrt N)$、領域 $O(N+M+C+N\lceil N/64\rceil)$。二部グラフの最小頂点被覆から最大反鎖も得る。

```cpp
#include "daily/graph/PosetChainDecomposition.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,2},{1,2},{2,3},{2,4} };
    auto ans=eez::daily::decompose_reachability_poset(5,e);
    return !(ans.chains.size()==2 && ans.maximum_antichain.size()==2);
}
```
