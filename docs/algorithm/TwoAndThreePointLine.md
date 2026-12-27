---
title: シュート距離を二点・三点に分け、得点差が最大になるラインを選ぶ
documentation_of: ../../daily/algorithm/TwoAndThreePointLine.hpp
---

二チームの成功したシュート距離を与える。非負の整数距離 $D$ までを2点、これより遠ければ3点とする。 第一チームの得点差を最大化し、同差なら第一得点を最大化する。閾値と両得点を返す。

## API

`two_and_three_point_line(first,second)`。距離は非負32ビット、各100万件以下。

~~~cpp
#include "daily/algorithm/TwoAndThreePointLine.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> a{1,2,3},b{5,6}; auto z=two_and_three_point_line(a,b); assert(z.first==9 && z.second==6);
}
~~~

## 正当性と計算量

閾値を動かしても成功シュート距離を超えた時だけ得点が変わる。0での両得点から開始し、正の距離を小さい順に同距離まとめて二点へ移す。全候補を差と第一得点の辞書順で比較する。

時間 $O(N\log N)$、空間 $O(N)$（全シュート数 $N$）。
