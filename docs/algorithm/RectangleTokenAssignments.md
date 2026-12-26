---
title: 長方形制約つきの駒を別々の行・列にできるだけ置く
documentation_of: ../../daily/algorithm/RectangleTokenAssignments.hpp
---

駒ごとに置ける行列の長方形が指定される。各行・各列に高々一駒、各駒も一度だけという条件で最大個数を置き、割当を求める。

## API

`rectangle_token_assignments(h,w,rects)`。各長方形は `{top,left,bottom,right}`（下・右を含まない）。空の長方形にも対応。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleTokenAssignments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=rectangle_token_assignments(2,2,{{0,0,2,1},{0,1,2,2}}); assert(v[0] && v[1] && v[0]->r!=v[1]->r);
}
~~~
{% endraw %}

## 正当性

行→駒の入口→駒の出口→列に流す。各行、入口出口間、各列の容量を1にすることで全ての競合を表す。整数最大流の各単位は対応する実際のセルに駒を置く操作と一対一である。

## 計算量・制約

駒数 $K$、頂点数 $V=O(H+W+K)$、辺数 $E=O(H+W+K+\sum_i(h_i+w_i))$、配置数 $F$ として時間 $O(V+(F+1)E)$、空間 $O(V+E)$。
