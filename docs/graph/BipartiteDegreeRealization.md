---
title: 二部グラフの次数列実現 (BipartiteDegreeRealization)
documentation_of: ../../daily/graph/BipartiteDegreeRealization.hpp
---

左右それぞれの頂点の次数が与えられる。指定された次数を持つ単純二部グラフを求める。

## 問題例

各行・各列に置く 1 の個数が指定された 0–1 行列を構成する。

## API

- `bipartite_degrees_feasible(left,right)`: 実現可能なら `true`。負の次数や相手側頂点数を超える次数は実現不可。
- `realize_bipartite_degrees(left,right)`: 一つの辺集合または `nullopt`。頂点 ID は左右とも入力順で 0 始まり。実現可能なら空の辺列も成功であり、`nullopt` とは異なる。片側が空の場合、反対側の次数がすべて 0 なら成功。
- 同じ左右端点を持つ辺は一度しか現れません。辺集合の順序は未規定です。

## 計算量

判定 $O(N+M)$、構成 $O(N+M+E\log(N+M))$、構成の領域 $O(N+M+E)$。
左右の頂点数を $N,M$、実現できる場合の出力辺数を $E$ とする。出力が空なら辺を構成する費用はなく、両側とも空のときは定数時間・領域。
正次数の頂点だけを整列・ヒープに入れるため、その作業に含まれる頂点は両側で高々 $2E$。実現不可と判定した場合は構成の整列を行わない。
判定だけなら領域 $O(N+M)$。一方の頂点数が int の上限を超える入力は std::length_error。 C++20、AVX2 不要です。

Gale–Ryser の不等式で実現可能性を判定し、残り次数が大きい右頂点から辺を張る。

```cpp
#include "daily/graph/BipartiteDegreeRealization.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> left{2, 1}, right{1, 2};
    const auto e = realize_bipartite_degrees(left, right);
    assert(e && e->size() == 3);
}
```
