---
title: 出次数の偶奇を指定する辺の向き付け (OutdegreeParityOrientation)
documentation_of: ../../daily/graph/OutdegreeParityOrientation.hpp
---

無向多重グラフと各頂点の出次数の偶奇が与えられる。一部の辺の固定方向を守りながら、指定した偶奇を満たす全辺の向き付けを求める。

## 問題例

一部の辺の向きが固定された無向グラフに対し、全頂点の出次数の偶奇を指定通りにする向き付けを求める。

## API

- `orient_outdegree_parity(desired,edges)`: `desired[v]` は `unsigned char` の 0（偶数）か 1（奇数）。
- `ParityOrientationEdge{u,v,fixed}` の `fixed` は既定 `EdgeOrientation::Free` または `Forward`（u から v）、`Backward`（v から u）。
- `orient_even_outdegree(n,edges)`: 全頂点の出次数を偶数とする版。
- `feasible` が真なら `reversed[i]` が辺 $i$ を v から u に向けるかを返す。自己ループも出次数に 1 を寄与し、向きを変えても偶奇は変わらない。成功時の obstruction は空。
- 実現不能なら reversed は空。`obstruction` は、自由な辺だけで作る無向グラフの連結成分一つの頂点 ID 列。孤立点一つの場合もあり、昇順とは限らない。
  その成分の内部辺数（固定辺と自己ループも含む）に、成分から外へ向く固定辺の本数を足した偶奇が、指定された出次数の和の偶奇と異なる。
  外から成分へ入る固定辺は数えない。範囲外端点は std::out_of_range、0/1 以外の指定、不明な固定方向、偶数版の負の頂点数は `std::invalid_argument`。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N,M$ は頂点数・辺数です。全辺が自由で全頂点の出次数を偶数にする場合は、[AGC035 B](https://atcoder.jp/contests/agc035/tasks/agc035_b) に対応します。 C++20、AVX2 不要です。

自由な辺だけの全域森を取り、葉側から出次数の偶奇が合わない頂点の親辺を反転する。最後に根で偶奇が合わなければ、その成分全体が不可能性の証明になる。

```cpp
#include "daily/graph/OutdegreeParityOrientation.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ParityOrientationEdge> e{ {0, 1}, {1, 2} };
    const auto answer = orient_even_outdegree(3, e);
    assert(answer.feasible && answer.reversed[0] && !answer.reversed[1]);
}
```
