---
title: 点集合の凸包
documentation_of: ../../daily/geometry/ConvexHull.hpp
---

整数座標の点集合に対して、すべての点を含む最小の凸集合の境界を、頂点列として求める。

## API

- `eez::daily::convex_hull(points, keep_collinear=false)`：`std::vector<IntPoint>` を受け取り、凸包の境界を反時計回りに返す。始点は座標 $(x,y)$ の辞書順で最小の点。重複点と、末尾の始点の繰り返しは含めない。
- `keep_collinear=true` は辺上の入力点も含める。全点が一直線なら、`true` で重複を除いた全点、既定では両端を辞書順で返す。相異なる点が0個・1個なら、そのまま0点・1点を返す。

座標の絶対値は $10^9$ 以下とする。範囲は検査しない。

## 計算量

点数 $N\ge2$ に対して $O(N\log N)$ 時間・$O(N)$ 空間。$N\le1$ は定数時間・空間。

## 使用例

~~~cpp
#include "daily/geometry/ConvexHull.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> points{ {2, 0}, {1, 0}, {0, 0}, {1, 0}};
    assert(convex_hull(points).size() == 2);
    assert(convex_hull(points, true).size() == 3);
}
~~~
