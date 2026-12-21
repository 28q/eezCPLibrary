---
title: 二部グラフの重み付き最小辺被覆 (BipartiteMinimumWeightEdgeCover)
documentation_of: ../../daily/graph/BipartiteMinimumWeightEdgeCover.hpp
---

重み付き二部多重グラフが与えられる。すべての頂点が少なくとも一つの選択辺に接するように辺を選び、総重みを最小にする。

## 問題例

左右の各拠点が少なくとも一本の回線を持つよう、設置費用付きの回線候補から最小費用の組合せを求める。

## API

- `minimum_weight_bipartite_edge_cover(nl,nr,edges)`: 左右の頂点数と `WeightedEdgeCoverEdge{left,right,weight}`。左右の頂点 ID はそれぞれ 0 始まり。
- `BipartiteMinimumWeightEdgeCover{weight,edges}`: 最小総重みと採用辺の入力 ID を昇順で返す。
- 孤立頂点が一つでもあれば `nullopt`。片側だけが空であれば非空側はすべて孤立する。両側とも空なら成功し、重み 0 の空集合。
- 負重み・重み $0$・平行辺を許す。負重みの入力辺はすべて最適解に含める。既に覆われた頂点に接する辺でも、省くと費用が高くなるため。
- 辺重みの絶対値の総和は `INT64_MAX / 8` 以下で、超過は std::overflow_error。範囲外端点は std::out_of_range。不正入力は孤立頂点による不可能判定とは区別する。
- 頂点を選んで全辺を覆う「頂点被覆」ではなく、辺を選んで全頂点を覆う。

## 計算量

未被覆頂点がある場合、時間 $O(U(N+M)\log(N+M+2))$、領域 $O(N+M)$。
$N$ は左右の頂点数の和、$M$ は辺数、$U$ は負重みの辺だけでは覆えない頂点数です。補助フローの総流量は $U$。$U=0$ の場合や、検査後に孤立頂点を見つけた場合は時間 $O(N+M)$。 C++20、AVX2 不要です。

負重みの辺はすべて選び、残った頂点に必要な辺数の下限を最小費用循環で満たす。各入力辺の容量は 1。

```cpp
#include "daily/graph/BipartiteMinimumWeightEdgeCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<WeightedEdgeCoverEdge> links{ {0, 0, 1}, {0, 1, 2}, {1, 0, 2}, {1, 1, 8} };
    const auto result = minimum_weight_bipartite_edge_cover(2, 2, links);
    assert(result && result->weight == 4 && result->edges.size() == 2);
}
```
