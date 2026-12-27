---
title: 長方形を一枚一回まで等面積に二分し、上限以下の最大周長を求める
documentation_of: ../../daily/algorithm/BisectedRectanglePerimeters.hpp
---

正整数辺長の長方形から任意個を選び、それぞれ一本の直線で等面積に二分する。元の周長に切り口の両側を加えた全周長を考える。 指定上限を超えない最大値を返す。切断前から上限を超えるなら解なし。

## API

`bisected_rectangle_perimeters(rectangles,cap)`。辺は正整数、短辺合計200万以下、枚数10万以下、上限は有限非負。区間端の平方根には `long double` を用いる。

~~~cpp
#include "daily/algorithm/BisectedRectanglePerimeters.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {3,4} }; assert(bisected_rectangle_perimeters(a,21)==21.L && !bisected_rectangle_perimeters(a,13));
}
~~~

## 正当性と計算量

長方形の中心を通る切り口を回転すると、その長さは短辺から対角線まで連続に変わる。ある部分集合の切り口合計も区間になる。短辺合計 $s$ ごとに到達できる最大の対角線合計だけを0-1 DPで保存すれば、共通左端 $s$ の区間を取り漏らさない。

短辺合計 $S$、枚数 $N$ に対し時間 $O(NS)$、空間 $O(S)$。
