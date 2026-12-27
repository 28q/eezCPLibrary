---
title: 指定個数の各色を連結にして盤を塗り分ける
documentation_of: ../../daily/algorithm/ConnectedColorQuantities.hpp
---

色ごとの正の個数が与えられ、それらの和が盤面積に一致する。各色をちょうどその個数だけ使い、それぞれの色が四連結になる盤を構成する。

## API

`connected_color_quantities(h,w,counts)`。返す色は1始まり。空盤は空の counts のみ可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedColorQuantities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=connected_color_quantities(2,2,{1,3}); assert(a[0][0]==1 && a[1][0]==2);
}
~~~
{% endraw %}

## 正当性

各行の走査方向を交互にして全マスを結ぶ一本の隣接路を作る。各色をその路上の連続区間に塗れば、区間長が必要個数になり、各色はその部分路で連結になる。

## 計算量・制約

時間 $O(HW+K)$、出力を含む空間 $O(HW)$（$K$ は色数）。
