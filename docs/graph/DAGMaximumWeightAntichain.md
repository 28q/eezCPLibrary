---
title: DAG 到達順序の最大重み反鎖 (DAGMaximumWeightAntichain)
documentation_of: ../../daily/graph/DAGMaximumWeightAntichain.hpp
---

各頂点に重みを持つ DAG が与えられる。選んだ異なる二頂点の間ではいずれの向きにも到達できないようにし、選んだ頂点の重みの和を最大にする。

## 問題例

先行関係を含む候補から、互いに依存経路のない案だけを選んで、価値の合計を最大にする。

## API

- `maximum_weight_dag_antichain(weights,edges)`: 頂点重み列と有向辺の端点列を渡す。閉路は不可。
- `DAGMaximumWeightAntichain{weight,vertices}`: 最大重みと、選んだ入力頂点 ID の昇順列。空集合を選んでもよい。
- 直接辺だけでなく、途中に別の頂点を通る到達関係も考える。平行辺を許す。
- 非正重みの頂点は選ばないが、他の頂点間を結ぶ経路には含める。正の重みの総和が `int64_t` に収まらなければ `std::overflow_error`。閉路を含む場合は、正の重みがない場合も `std::invalid_argument`。

切断の始点側に左コピーがあり、右コピーがない頂点を選びます。比較できる二頂点では、左コピーから対応する右コピーへ経路があるため、同時には選べません。反鎖からは、反鎖の左コピーとその厳密な後続頂点の左右両コピーを始点側に置くことで、全正重みから反鎖の重みを引いた容量の切断を構成できます。

## 計算量

時間 $O(N^2(N+M))$、領域 $O(N+M)$（$N\geq 1$）。空グラフは定数時間・領域で重み $0$ と空集合を返す。
$N,M$ は頂点数・辺数。最大流のグラフは $2N+2$ 頂点で、到達可能な頂点対をすべて列挙する必要はありません。 C++20、AVX2 不要です。

各頂点を左右に複製し、右側の頂点を経由して到達順序を表す。推移閉包を列挙せず、重み付きの最小カットから反鎖を復元する。

```cpp
#include "daily/graph/DAGMaximumWeightAntichain.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> weights{8, -2, 6, 5};
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {0, 3} };
    const auto answer = maximum_weight_dag_antichain(weights, edges);
    assert((answer.weight == 11 && answer.vertices == std::vector<int>{2, 3}));
}
```
