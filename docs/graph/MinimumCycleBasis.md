---
title: 無向グラフの最小重みサイクル基底 (MinimumCycleBasis)
documentation_of: ../../daily/graph/MinimumCycleBasis.hpp
---

非負重み付き無向多重グラフが与えられる。辺集合の排他的論理和で全閉路を表せる独立な単純閉路の組のうち、重みの総和が最小のものを求める。

## 問題例

配線網の任意の閉ループを、合計長さの短い独立ループの組から合成できるようにする。

## API

- `minimum_cycle_basis(n,edges)`: 無向辺 `CycleBasisEdge{u,v,weight}` の列。重みは `uint64_t`、全入力辺の重みの総和は `INT64_MAX` 以下（超過は `std::overflow_error`）。頂点は $0$ 始まり、頂点数の上限は `INT_MAX/2`。
- `MinimumBasisCycle{weight,vertices,edges}` の列を返す。各閉路で始点を頂点列の最後にも置く。長さ $L$ の閉路なら、頂点列は $L+1$、入力辺 ID 列は $L$。第 $i$ 辺が第 $i$・第 $i+1$ 頂点を結ぶ。
- 平行辺を使う 2 辺閉路、自己ループ、非連結グラフを扱う。閉路がなければ空。最適基底が複数ならその一つ。返す閉路数は $M-N+C$（$C$ は孤立点を含む連結成分数）で、全閉路を列挙するものではない。
- 基底全体の重みを足す場合、同じ辺が複数閉路に現れるため、必要なら別の桁幅を使う。

## 計算量

頂点数 $N$、辺数 $M$、閉路空間の次元 $R$、$B=\lceil R/64\rceil$ とする。最短路探索を実行する始点の延べ数を $P$、復元した全閉路の長さの総和を $L$ とすると、時間 $O(1+(N+M)\alpha(N+1)+P(N+M)\log(N+M+2)+R^2B)$、領域 $O(1+N+M+RB+L)$。$P\le RN$、$L\le RN$。
$R=0$ なら入力検査と Union-Find による全域森構築だけで、探索は行わない。小～中規模向け。重み同値なら歩数を最小にし、投影した閉歩道に余分な閉路が残らないようにします。参考：[Kavitha ほかの最小サイクル基底論文](https://link.springer.com/article/10.1007/s00453-007-9064-z)。 C++20、AVX2 不要です。

全域森外の辺を閉路空間の座標として、選択済み閉路と直交する支持ベクトルを管理する。支持との内積が奇数になる最短閉路を、偶奇で頂点を二層に分けた最短路から求める。

```cpp
#include "daily/graph/MinimumCycleBasis.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<CycleBasisEdge> edges{ {0, 1, 3}, {1, 2, 2}, {2, 0, 1}, {2, 2, 4} };
    const auto basis = minimum_cycle_basis(3, edges);
    assert(basis.size() == 2 && basis[0].weight + basis[1].weight == 10);
}
```
