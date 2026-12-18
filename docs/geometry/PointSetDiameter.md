---
title: 点集合の直径・最遠点対
documentation_of: ../../daily/geometry/PointSetDiameter.hpp
---

整数座標の点列に対して、ユークリッド距離が最大となる入力位置の組と、その平方距離を求める。

## API

- `eez::daily::point_set_diameter(points)`：`IntPoint` の列を受け取り、元の0始まり添字の対 `first, second` と、`int64_t` の平方距離 `distance_squared` を返す。
- 2点以上なら異なる添字を選ぶ。同距離なら、添字を昇順に並べた対が辞書順最小のものを選ぶ。
  空なら `nullopt`、1点なら $(0,0)$、2点以上がすべて同じ座標なら $(0,1)$ を返す。後二者の平方距離は0。

各座標の絶対値は $10^9$ 以下。範囲は検査しない。

## 計算量

入力長 $N\ge2$ で $O(N\log N)$ 時間・$O(N)$ 空間。$N\le1$ は定数時間・空間。
凸包の構築と元の添字の対応付けを行った後、最遠候補を回転キャリパー法で列挙する段階は凸包の頂点数に対して線形。

## 使用例

~~~cpp
#include "daily/geometry/PointSetDiameter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> points{ {0, 0}, {2, 2}, {0, 2}, {2, 0}, {0, 0}};
    const auto answer = point_set_diameter(points);
    assert(answer && answer->first == 0 && answer->second == 1 && answer->distance_squared == 8);
}
~~~
