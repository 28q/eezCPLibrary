---
title: 三色から一個ずつ選び、三対の差の二乗の総和を最小化する
documentation_of: ../../daily/algorithm/ThreeColorSquaredDispersion.hpp
---

値を持つ品が三色に分かれている。各色から一個ずつ選んだ値を $x,y,z$ とする。 $(x-y)^2+(y-z)^2+(z-x)^2$ の最小値と選んだ品の三添字を返す。空の色があれば解なし。

## API

`three_color_squared_dispersion(groups)`。各値は絶対値10億以下。

~~~cpp
#include "daily/algorithm/ThreeColorSquaredDispersion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::vector<std::int32_t>,3>g;g[0]={1};g[1]={2};g[2]={4};assert(three_color_squared_dispersion(g)->score==14);
}
~~~

## 正当性と計算量

どの色が最小・中央・最大かを全6通り試す。中央の値を固定すると、左右を中央に近づけることで三つの差はどれも増えない。従って他色の直前・直後の値を二分探索するだけでよい。

総品数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
