---
title: 指定の折線で透明な点群を折り重ねる
documentation_of: ../../daily/algorithm/TransparentDotFolds.hpp
---

整数格子上の点集合と縦・横の折線列に対し、各折線より大きい座標側を鏡映して点を重ねる。折線上は保持し、重なる点は一つになる。

## API

`transparent_dot_folds(dots,folds)`。dotsはCell(行,列)、折線の組は {'x',列} または {'y',行}。結果は (行,列) の64bit座標。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TransparentDotFolds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=transparent_dot_folds({{0,0},{0,4},{1,1}},{{'x',2}}); assert(z.counts[0]==2);
}
~~~
{% endraw %}

## 正当性

各点で折り方向の座標vを min(v,2k−v) に写すことが一回の折り操作。像の集合を取ることで、同じ場所に来た印を正しく一つへまとめる。

## 計算量・制約

初期点数 $N$、折り数 $F$。時間 $O((F+1)N\log(N+2))$、空間 $O(N+F)$。
