---
title: 原点からの距離で与えられる格子点値の中心正方形範囲和閾値
documentation_of: ../../daily/algorithm/AppleGardenBoundary.hpp
---

整数格子の点(x,y)に |x|+|y| 個の実がある。原点中心の軸平行正方形を格子点まで拡げ、指定した総数に達する最小の半辺長と周長を求める。

## API

`apple_garden_boundary(required)`。必要数は64bit符号なし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AppleGardenBoundary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=apple_garden_boundary(13); assert(z.radius==2 && z.perimeter==16);
}
~~~
{% endraw %}

## 正当性

半辺rなら各軸成分の絶対値の総和を等しい2r+1本の行・列で数えると、総数は2r(r+1)(2r+1)。この単調な式のしきい値を二分探索する。

## 計算量・制約

必要数 $A$ に対して時間 $O(\log(A+2))$、空間 $O(1)$。判定は除算で積のオーバーフローを避ける。
