---
title: 二部グラフの次数列実現 (BipartiteDegreeRealization)
documentation_of: ../../daily/graph/BipartiteDegreeRealization.hpp
---

左右それぞれの頂点の次数が与えられる。指定された次数を持つ単純二部グラフを求める。

## 問題例

各行・各列に置く 1 の個数が指定された 0–1 行列を構成する。

## API

- `bipartite_degrees_feasible(left,right)`: 実現可能なら `true`。負の次数や相手側頂点数を超える次数は実現不可。
- `realize_bipartite_degrees(left,right)`: 一つの辺集合または `nullopt`。頂点 ID は左右とも入力順。
- 同じ左右端点を持つ辺は一度しか現れません。辺集合の順序は未規定です。

## 計算量

判定 $O(N+M)$、、構成 $O((N+M+E)\log(N+M+2))$、、構成の領域 $O(N+M+E)$。
左右の頂点数を $N,M$、出力辺数を $E$ とします。 C++20、AVX2 不要です。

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
