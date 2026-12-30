---
title: 半径が1ずつ減少する一次元近傍伝播で全点を覆う最小初期半径
documentation_of: ../../daily/algorithm/LineCascadeRadius.hpp
---

## 問題

数直線上のマーカー列に対し、任意実数地点から半径 R で合図を送る。新しく届いた各点から、世代ごとに半径を1減らして全点へ届く最小 R を求める。

## API

`line_cascade_radius_twice(markers)` は最小半径の2倍を表す整数を返す。

座標は相異なる int。自分の中継は最初の受信直後に一度だけで、負の半径では送らない。

## 計算量

N は点数、D は座標幅。 時間 $O(N\log N+N\log(D+2))$、領域 $O(N)$。

## なぜ正しいか

左側を全て覆う再発信半径は、次に届く左端までの距離と、その左端の必要半径+1の最大値を最小化したもの。二項の単調性で交点を探し、右側も同様。初回の区間で両側を接続できる最小の半整数半径を探す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineCascadeRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(line_cascade_radius_twice({0,4,8})==8);
}
~~~
{% endraw %}
