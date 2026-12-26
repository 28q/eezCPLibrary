---
title: 長さ通りに左右へ進んで通過範囲の幅を最小化する
documentation_of: ../../daily/algorithm/SignedStepMinimumSpan.hpp
---

整数直線を零から出発し、順番の決まった各歩幅で左か右へ進む。経路全体の最大座標と最小座標の差を最小化する。

## API

`eez::daily::signed_step_minimum_span(a)`

最小の通過幅。歩幅零、空列も可。 各歩幅は非負、最大歩幅 $D\le2\cdot10^5$。大きい歩幅は length_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(ND)$ 時間、$O(D)$ 空間（全歩幅零のときは $O(N)$ 時間）。

## 使用例

~~~cpp
#include "daily/algorithm/SignedStepMinimumSpan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(signed_step_minimum_span({2,3,2})==3);
}
~~~

## 成立する理由

常に零の方向に進めば座標を $[-D,D]$ に保てる。そこで幅が $2D$ を超える状態は捨てる。左端から現在位置までの距離を固定すると幅が小さい状態が常に有利で、この距離だけを添字にして二方向を更新できる。

**関連問題：** [CF1579G](https://codeforces.com/contest/1579/problem/G)
