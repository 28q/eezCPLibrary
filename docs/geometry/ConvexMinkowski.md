---
title: 凸多角形のミンコフスキー和
documentation_of: ../../daily/geometry/ConvexMinkowski.hpp
---

2つの凸集合に対して、各集合から1点ずつ選んだときのベクトル和全体が作る凸集合の頂点を求める。

## API

- `eez::daily::convex_minkowski_sum(a,b)`：結果の頂点を最下点（同じ高さなら左端）から反時計回りに返す。途中の共線点や閉じるための始点の繰り返しは含めない。
- 入力は`IntPoint` 列。各集合は空・点・相異なる2点を端点とする線分・厳密凸多角形のいずれか。多角形は反時計回りの頂点列で、始点を繰り返さない。始点は任意。片方が空なら、入力検査をせず空を返す。

両方が非空なら、座標の絶対値が $5\cdot10^8$ を超えると `out_of_range`。線分の端点が同じか、多角形の連続する3頂点が厳密に左折しなければ `invalid_argument`。
自己交差は検査しないため、単純な厳密凸多角形であることは呼び出し側が保証する。出力座標の絶対値は $10^9$ 以下。

## 計算量

辺方向の順序を使ったマージで、頂点数 $N,M$ に対し時間 $O(N+M)$、出力以外の追加領域 $O(1)$。片方が空なら定数時間。

## 使用例

~~~cpp
#include "daily/geometry/ConvexMinkowski.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> a{ {2, 0}, {0, 0}}, b{ {0, 0}, {0, 1}};
    const std::vector<IntPoint> want{ {0, 0}, {2, 0}, {2, 1}, {0, 1}};
    assert(convex_minkowski_sum(a, b) == want);
}
~~~
