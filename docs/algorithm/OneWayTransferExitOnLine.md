---
title: 数直線上の始終点対の無料転送先を共通に選ぶ距離和最小化
documentation_of: ../../daily/algorithm/OneWayTransferExitOnLine.hpp
---

## 問題

数直線上の複数の輸送元と配送先が与えられる。原点から一つの共通出口まで無料の片道転送を使えるとき、各荷物を直送するか転送するかを選んだ総移動距離の最小値と出口位置を求める。

## API

`minimum(trips)` に 32 ビット整数の `(出発,到着)` の列を渡す。返り値は `total` と最適な出口 `exit`。入口は 0 で転送方向は固定。何も得しない時は `exit=0`。

## 計算量

輸送件数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

一件の直送距離から入口への距離を引いた値を $h$、配送先を $b$ とする。出口 $y$ による節約は $\max(0,h-|y-b|)$。正の $h$ だけが寄与し、勾配は $b-h,b,b+h$ の三点で変化する。各山形関数の折れ点を並べて傾きを積分すれば、最大の総節約額とそれを達成する出口が求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayTransferExitOnLine.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OneWayTransferExitOnLine;std::vector<P::Trip> a{{-5,-7},{-3,10},{-2,7}};
    assert(P::minimum(a).total==10);
}
~~~
{% endraw %}
