---
title: DAG の推移簡約 (DAGTransitiveReduction)
documentation_of: ../../daily/graph/DAGTransitiveReduction.hpp
---

有向非巡回グラフが与えられる。頂点間の到達可能性を変えずに残す最小の辺集合を求める。

## 問題例

作業間の依存関係から、他の作業を経由すれば分かる冗長な先行制約を取り除く。

## API

- `dag_transitive_reduction(n,edges)`: 頂点数と有向辺の端点列を渡す。
- 自己ループを含む閉路があれば `nullopt`。DAG なら残す入力辺 ID を昇順で返す。辺がなければ成功した空列であり、失敗とは異なる。
- 平行辺は同じ到達可能性を持つため、残すなら元の ID が最小の一辺。重みは対象外。負の頂点数は std::invalid_argument、範囲外の端点は std::out_of_range。推移簡約は照会用の到達行列や経路を返さない。

## 計算量

時間 $O((N+M)(1+\lceil K/64\rceil)+M\log(M+2))$、領域 $O(N+M)$。
$N,M$ は頂点数・入力辺数。閉路があれば入力検査とトポロジカルソートまでを $O(N+M)$ 時間で行い、簡約のための整列・伝播はしません。$K$ は平行辺を除いた後、入次数が 2 以上で、出次数が 2 以上の頂点から入辺を持つ頂点数です。$K=0$ ならビット伝播は行いません。 C++20、AVX2 不要です。

終点をトポロジカル順に見て、すでに検討した出辺を通って到達可能ならその出辺を除く。到達状況を 64 終点ずつまとめて伝播する。

```cpp
#include "daily/graph/DAGTransitiveReduction.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{ {0, 1}, {0, 2}, {1, 2}, {0, 1} };
    const auto reduced = dag_transitive_reduction(3, e);
    assert((reduced == std::vector<std::size_t>{0, 2}));
}
```
