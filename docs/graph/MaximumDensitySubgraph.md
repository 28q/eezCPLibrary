---
title: 最密な誘導部分グラフ
documentation_of: ../../daily/graph/MaximumDensitySubgraph.hpp
---

非負重み付き無向多重グラフに対し、含まれる辺の重みの和を頂点数で割った値が最大の誘導部分グラフを求める。

辺は両端を選んだ時に一度だけ数える。並行辺・自己ループを許す。0 頂点の結果は空集合と比 0。分母で拡大した全辺の重みの総和は符号付き64ビットに収まること。

## 問題例

交流の強さが付いたネットワークで、人数あたりの内部の交流量を最大にするグループとその値を求める。

## API

`maximum_density_subgraph(n, edges)` に `DensityEdge{a,b,weight}` の列を渡す。結果の `numerator,denominator` は既約の比、`vertices` は最適な頂点集合。

## 計算量

最大流を高々 $N+1$ 回解く。Dinic の一般上界では時間 $O((N+1)(N+2)^2(N+M+1))$、領域 $O(N+M)$。現在の比を $p/q$ として $q$ 倍の辺重みから選択頂点ごとに $p$ を引く最適集合を最小カットで得る。比が真に改善すると選択頂点数が減る。

```cpp
#include "daily/graph/MaximumDensitySubgraph.hpp"
int main() {
    std::vector<eez::daily::DensityEdge> e={ {0,1,5},{1,2,1} };
    auto x=eez::daily::maximum_density_subgraph(3,e);
    return !(x.numerator==5 && x.denominator==2);
}
```
