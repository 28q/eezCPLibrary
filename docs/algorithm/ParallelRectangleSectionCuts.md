---
title: 長方形を横断せずに平行線で指定数の非空区画へ分ける
documentation_of: ../../daily/algorithm/ParallelRectangleSectionCuts.hpp
---

軸平行の長方形の集合に対し、水平または垂直な平行線をK−1本引き、どの長方形の内部も切らずに各区画に1個以上が属する分割を求める。

## API

`parallel_rectangle_section_cuts(rects,k)`。各長方形は [x1,y1,x2,y2]、幅・高さは正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelRectangleSectionCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=parallel_rectangle_section_cuts({{0,0,1,1},{1,0,2,1},{2,0,3,1}},3); assert(p && p->axis==0 && p->lines.size()==2);
}
~~~
{% endraw %}

## 正当性

軸に投影し、内部の重なる区間を連結成分へまとめる。同じ成分の間を切るとどれかの長方形を横断する。成分の両端がただ接する点なら切断でき、成分がK個以上あるときだけ必要本数を選べる。

## 計算量・制約

長方形数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。
