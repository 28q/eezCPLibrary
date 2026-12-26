---
title: 直交する切断で分けた全区画の点数の最小・最大
documentation_of: ../../daily/algorithm/CutPointPortions.hpp
---

長方形の内部にある点と、幅全体・高さ全体を貫く切断線が与えられる。点を線上に置かないとき、すべての区画の点数の最小・最大を求める。

## API

`cut_point_portions(h,w,rows,cols,points)`。切断位置と点は開区間内の整数座標。重複切断・境界・線上の点を拒否し、重なる点は別々に数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CutPointPortions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((cut_point_portions(4,4,{2},{2},{{1,1},{1,1},{3,3}})==std::pair<std::size_t,std::size_t>{0,2}));
}
~~~
{% endraw %}

## 正当性

各点の属する区画は行と列それぞれで手前にある切断位置の個数で一意に決まる。空でない区画だけを数え、その数が全区画数より小さければ最小は0。

## 計算量・制約

点数 $P$、切断数 $L$ に対し時間 $O((P+L)\log(P+L+2))$、領域 $O(P+L)$。座標は int。
