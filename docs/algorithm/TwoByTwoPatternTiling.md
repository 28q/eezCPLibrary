---
title: 指定セルを重ならない2×2タイルだけで正確に覆う
documentation_of: ../../daily/algorithm/TwoByTwoPatternTiling.hpp
---

二値盤に対し、1のセルだけを互いに重ならない軸平行の2×2正方形ですべて覆えるかを判定し、可能ならタイルの位置を求める。

## API

`two_by_two_pattern_tiling(bits)`。すべて0は空の解。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoByTwoPatternTiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=two_by_two_pattern_tiling({"110","110"}); assert(p && p->size()==1 && (p->front()==Cell{0,0}));
}
~~~
{% endraw %}

## 正当性

残った1のうち辞書順最小のセルを覆うタイルは、それを左上に持つものに限る。他の配置では既に使ったセルまたは0を覆う。したがって唯一の候補を消す処理を繰り返せばよい。

## 計算量・制約

時間・空間ともに $O(HW)$。
