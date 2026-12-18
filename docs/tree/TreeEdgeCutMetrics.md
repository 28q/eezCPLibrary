---
title: 木の各辺を切った両側の直径とサイズ (TreeEdgeCutMetrics)
documentation_of: ../../daily/tree/TreeEdgeCutMetrics.hpp
---

非負長さ付きの無向森が与えられる。各辺を一つだけ切ったとき、その両側の連結成分のサイズ・直径と、元の辺の端点からの最遠距離を求める。

## 問題例

木状の道路網で各道路が通れない場合について、両側の地区数と、各地区側で最も遠い二地点を列挙する。

切断辺を通るパスの最大長は、両側の端点からの最遠距離と、その辺の長さの和です。これと両側の直径を比較することで、[Library Checker: Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter) の木全体の直径も求められます。

## API

- `tree_edge_cut_metrics(n,edges)`: 非負長さの `TreeLengthEdge{u,v,length}` を持つ無向森。
- `result[i][0]` は入力辺 $i$ を消したときの u 側、`result[i][1]` は v 側。
- `vertex_count` はその側の頂点数（`size_t`）。他の連結成分は含めない。`eccentricity`・`farthest` は元の端点からその側の最遠距離と頂点 ID。
- `diameter`・`diameter_start`・`diameter_end` は側の直径と端点 ID。長さ $0$ の一点パスを許す。
- 同距離の最遠頂点は ID 最小。直径端点は昇順で返し、同長ならその組が辞書順最小。両端同一の一点も候補に含める。
- 切断前の各連結成分の直径が `int64_t` に収まること（範囲超過は std::overflow_error）。離れた成分の辺長や、枝分かれを含む全辺長の合計に対する制限ではない。
  切断同士は独立。他の成分の頂点は答えに含まない。辺がなければ、孤立頂点があっても結果列は空。非空の頂点集合の前処理は行う。

各側の頂点 ID は元のグラフ上の番号。長さ 0 の枝では、最遠点や端点が入力辺に接する頂点と一致するとは限らない。
閉路・平行辺・自己ループや負の辺長は std::invalid_argument、範囲外の端点は std::out_of_range。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N,M$ は頂点数・辺数です。 C++20、AVX2 不要です。

各頂点の隣接方向ごとの部分木の最長の枝と直径を集約する。前後の累積値で切る辺だけを除くため、全辺の両側を線形時間で調べられる。

```cpp
#include "daily/tree/TreeEdgeCutMetrics.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeLengthEdge> edges{ {0, 1, 8}, {1, 2, 3}, {2, 3, 4} };
    const auto result = tree_edge_cut_metrics(4, edges);
    assert(result[1][0].diameter == 8 && result[1][1].diameter == 4);
}
```
