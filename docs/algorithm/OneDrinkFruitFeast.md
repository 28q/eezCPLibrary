---
title: 一度だけ満腹度を半分にし二種類の果物を食べる
documentation_of: ../../daily/algorithm/OneDrinkFruitFeast.hpp
---

初め満腹度は 0。上限 $T$ を超えない範囲で、食べるたびに $A$ または $B$ を加えられる。途中で一度だけ水を飲むと切り捨て半分になる。 到達できる最大の満腹度を求める。

## API

`one_drink_feast(cap,a,b)` は最大値。果物の増分は正。メモリは上限に比例するため公式規模 $T\le5\cdot 10^6$ 等に適する。

~~~cpp
#include "daily/algorithm/OneDrinkFruitFeast.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(one_drink_feast(8,5,6)==8);
}
~~~

## 正当性と計算量

水の前後の 2 層を作る。果物を食べる遷移は正方向だけなので、第一層は満腹度昇順で全到達状態を計算できる。第一層の $x$ から第二層の $\lfloor x/2\rfloor$ に移した後、もう一度同じ正方向の閉包を取る。水なしの解も比較する。

時間・空間とも $O(T+1)$。
