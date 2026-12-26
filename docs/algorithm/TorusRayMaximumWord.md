---
title: トーラス盤を八方向に直進して最大の数列を読む
documentation_of: ../../daily/algorithm/TorusRayMaximumWord.hpp
---

正方形の数字盤から開始セルと八近傍方向を一つ選び、端をまたいで辺長ぶんの数字を読む。得られる最大の数字列と読み始めの座標・方向を求める。

## API

`torus_ray_maximum_word(g)` 。正方形非空で数字0〜9。整数に変換せず `TorusRayWord{digits,start,step}` を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TorusRayMaximumWord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(torus_ray_maximum_word({"18","24"}).digits=="84");
}
~~~
{% endraw %}

## 正当性

開始点と方向の全組で長さが等しい。したがって数値の大小は桁列の辞書順と一致し、各候補を桁溢れなしに比較できる。

## 計算量・制約

辺長 $N$ に対し時間 $O(N^3)$、領域 $O(N)$。
