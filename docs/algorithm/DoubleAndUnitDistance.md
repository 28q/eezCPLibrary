---
title: 整数の倍化・単位増減で目標に達する最短手数を求める
documentation_of: ../../daily/algorithm/DoubleAndUnitDistance.hpp
---

非負整数 $x,y$ が与えられる。現在値を 2 倍するか 1 増減するとき、$x$ から $y$ にする最少手数を求める。

## API

`eez::daily::double_and_unit_distance(x,y)`

全整数の BFS をせず、64 bit 幅の入力に答える。 非負 int64_t 向け。負の入力は invalid_argument。開始値と目標が同じなら 0。

**計算量：** $O(\log^2(y+2))$ 時間、$O(\log(y+2))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DoubleAndUnitDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(double_and_unit_distance(3,9)==3);
}
~~~

## 成立する理由

最後の倍化の後の単位操作が 2 回以上なら、同じ向きの 2 手を倍化前の 1 手に移せる。よって $y$ が偶数なら $y/2$、奇数なら切り下げ・切り上げ半分だけを遡り、倍化しない場合とも比較する。各深さで得る整数は高々二つ。

**関連問題：** [ABC188F](https://atcoder.jp/contests/abc188/tasks/abc188_f)
