---
title: 一回に一品を一だけ増やし、積を最大にする増加後の配置を求める
documentation_of: ../../daily/algorithm/MaximumIncrementProduct.hpp
---

非負整数の列がある。指定回数 $K$ だけ、一つの要素を選び1増やす。増加回数を各品に自由に割り当てる。 積を最大化する最終列と、その積の法1,000,000,007での値を返す。

## API

`maximum_increment_product(a,k)`。入力・手数は非負32ビット、結果列の各値は64ビット。空列は0手のときのみ可能（空積は1）。

~~~cpp
#include "daily/algorithm/MaximumIncrementProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,4}; auto z=maximum_increment_product(a,5); assert(z.product==20);
}
~~~

## 正当性と計算量

現在値 $x\le y$ に対し、1を小さい側へ足した積 $(x+1)y$ は $x(y+1)$ 以上。他の要素は非負なので、この交換を繰り返して最小群から埋める配分が最適になる。整列した値の次の高さまでの全増分を一括で計算し、最後の端数だけ一部を1高くする。

時間 $O(N\log N)$、空間 $O(N)$。
