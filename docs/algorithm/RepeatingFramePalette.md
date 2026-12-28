---
title: 外周から周期的に塗る格子の点色と色別の総数を求める
documentation_of: ../../daily/algorithm/RepeatingFramePalette.hpp
---

長方形を外側から内側に一周ずつ周期P色で塗る。各位置の色と、全体に必要な各色のタイル数を巨大な盤を展開せず返す。

## API

`RepeatingFramePalette(h,w,p)` の `color(cell),counts()`。色0..p−1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatingFramePalette.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RepeatingFramePalette z(5,5,2);assert(z.counts()[0]==17&&z.color({2,2})==0);
}
~~~
{% endraw %}

## 正当性

深さは四辺への最短距離。同色の通常枠の周長は等差列で、最内の1行・1列を最後に加算する。

## 計算量・制約

点照会 $O(1)$、全色 $O(P)$。正の32bit辺長・64bit枚数。
