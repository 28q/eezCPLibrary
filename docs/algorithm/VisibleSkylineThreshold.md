---
title: 全ての建物を見通せない観測高さの上限を求める
documentation_of: ../../daily/algorithm/VisibleSkylineThreshold.hpp
---

正の座標に並んだ垂直な建物について、原点上の高さ $h\ge0$ から全てを見通せない最大の高さと遮る隣接対を求める。

## API

`eez::daily::visible_skyline_threshold(buildings)`

該当する高さがなければ nullopt。あれば numerator/denominator と建物対 front, back。 座標は正の狭義昇順、各高さは非負 int。視線が途中の建物の上端に触れても不可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 回の64ビット有理比較、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/algorithm/VisibleSkylineThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=visible_skyline_threshold({ {1,3},{2,4} }); assert(q && q->numerator==2 && q->denominator==1);
}
~~~

## 成立する理由

全屋根への視線の傾きが手前から厳密に増加することが必要十分。各隣接対で傾きが等しい観測高さは二屋根を結ぶ直線の切片であり、その最大値で初めて全対の境界を越える。

**関連問題：** [ABC385F](https://atcoder.jp/contests/abc385/tasks/abc385_f)
