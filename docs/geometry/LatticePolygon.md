---
title: 格子多角形の内部点・境界点の個数
documentation_of: ../../daily/geometry/LatticePolygon.hpp
---

外周と穴の頂点が整数座標の多角形に対して、穴をくり抜いた領域の内部・境界の格子点数と、面積の2倍を求める。

## API

- `eez::daily::lattice_polygon_counts(outer, holes={})`：
  `area_twice` は穴の面積を除いた面積の2倍、`boundary` は外周と穴の縁の格子点数、`interior` は領域の厳密な内部の格子点数。
  穴の縁は境界に含め、穴の内部は数えない。いずれも `uint64_t`。
- 各周は `IntPoint` の3点以上の列。始点は末尾に書かない。向きは外周・穴それぞれ任意。
- 外周と各穴は単純で、穴は外周の厳密な内部にあり、互いに接触・交差・包含しないこと。
  単純性や穴の配置を検査するAPIではない。

座標の絶対値は $10^9$ 以下とする。各周の符号付き面積の計算で途中の和が `int64_t` を超えるか、
境界点の合計が `uint64_t` を超えると `overflow_error`。
周が3点未満、面積0、隣接頂点が重複している場合など、一部の不正入力には `invalid_argument`。

## 計算量

外周と全穴の頂点数の合計を $N$、座標の絶対値の上限を $C$ とすると、時間 $O(N\log C)$、追加領域 $O(1)$。$C\le1$ では線形時間。
境界点数を辺の座標差の最大公約数で数え、面積を $A$、境界点数を $B$、穴数を $H$ とする Pick の定理 $I=A-B/2+1-H$ を使う。

## 使用例

~~~cpp
#include "daily/geometry/LatticePolygon.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> outer{ {0, 0}, {3, 0}, {3, 3}, {0, 3}};
    const std::vector<std::vector<IntPoint>> holes{
        { {1, 1}, {1, 2}, {2, 2}, {2, 1}}
    };
    const auto result = lattice_polygon_counts(outer, holes);
    assert(result.area_twice == 16 && result.boundary == 16 && result.interior == 0);
}
~~~
