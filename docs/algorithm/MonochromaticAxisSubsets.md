---
title: 行集合と列集合の直積を単色にして最大化する
documentation_of: ../../daily/algorithm/MonochromaticAxisSubsets.hpp
---

整数盤から空でない行集合と列集合を選び、交点の値を全て同じにする。選ばれた交点の最大個数と選択集合を求める。

## API

`monochromatic_axis_subsets(a)`。短い辺は20以下。空盤は nullopt。選択列・行は連続でなくてよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromaticAxisSubsets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=monochromatic_axis_subsets({{2,9,2},{2,8,2}}); assert(p && p->area==4);
}
~~~
{% endraw %}

## 正当性

短辺側の各非空部分集合を固定し、反対側の線からその交点が全て等しいものだけを拾う。同じ値の線は全て併用できるので、最頻の共通値が最適。

## 計算量・制約

$a=\min(H,W)\le20,b=\max(H,W)$ として期待時間 $O(2^a ab)$、空間 $O(a+b)$。
