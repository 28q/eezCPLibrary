---
title: 水平・垂直線分のうち2本以上で覆われる格子点を重複なく数える
documentation_of: ../../daily/algorithm/AxisStrokeOverlapCount.hpp
---

整数端点を持つ閉じた水平・垂直線分の多重集合を与える。同一直線上での重なりや交差点を含め、全線分のうち2本以上に属する異なる格子点の個数を求める。

## API

`axis_stroke_overlap_count(segments)`。各要素は{x1,y1,x2,y2}。斜線は対象外。最大20万本。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AxisStrokeOverlapCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto n=axis_stroke_overlap_count({{0,0,4,0},{2,0,6,0},{3,-2,3,2}}); assert(n==3);
}
~~~
{% endraw %}

## 正当性

各水平線・垂直線の上で被覆が1回と2回以上の区間を掃き出す。2回以上の水平・垂直区間の点数を足し、それら相互の交差を引く。まだ数えていない点は水平1回・垂直1回の交差に限られるのでこれを加える。交差は閉区間の直交走査で数える。

## 計算量・制約

線分数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。長い線分の格子点を展開しない。
