---
title: 最密な誘導部分グラフ
documentation_of: ../../daily/graph/MaximumDensitySubgraph.hpp
---

非負重み付き無向多重グラフに対し、含まれる辺の重みの和を頂点数で割った値が最大の誘導部分グラフを求める。

辺は両端を選んだ時に一度だけ数える。平行辺を個別に足し、自己ループは頂点を選んだ時に一度だけ足す。
$N>0$ なら非空集合から選ぶ。0 頂点だけは空集合と比 $0/1$ を返す。

## 問題例

交流の強さが付いたネットワークで、人数あたりの内部の交流量を最大にするグループとその値を求める。

## API

`maximum_density_subgraph(n, edges)` に `DensityEdge{a,b,weight}` の列を渡す。結果の `numerator,denominator` は既約比、`vertices` は頂点番号の昇順の最適集合。最適密度が同じとき、最大の頂点数を選ぶ保証はない。全辺の重みが 0 で $N>0$ なら頂点 0 だけを返す。
全入力辺の重みの総和と、途中で用いる各既約分母を掛けた総和は `long long` に収まること。超過は `std::overflow_error`。これは入力総和と各試行の条件であり、答えの既約比が表せるだけでは不十分。負の重み・頂点数は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。

## 計算量

最大流を高々 $N+1$ 回解く。Dinic の一般上界では時間 $O((N+1)(N+2)^2(N+M+1))$、領域 $O(N+M)$。現在の比を $p/q$ として $q$ 倍の辺重みから選択頂点ごとに $p$ を引く最適集合を最小カットで得る。最初の最小カットで得た集合を基準にすると、以降の厳密な改善では選択頂点数が減る。初期の仮解（密度 $0$・頂点 $0$ のみ）から最初の集合へは、頂点数が増えることがある。全辺の重みが $0$ の場合は最大流を構築せず時間・領域 $O(1+N+M)$ で返る。

```cpp
#include "daily/graph/MaximumDensitySubgraph.hpp"
int main() {
    std::vector<eez::daily::DensityEdge> e={ {0,1,5},{1,2,1} };
    auto x=eez::daily::maximum_density_subgraph(3,e);
    return !(x.numerator==5 && x.denominator==2);
}
```
