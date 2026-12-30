---
title: 端点を厳密内部の未選択座標へ移す連続整数集合化の最少・最多回数
documentation_of: ../../daily/algorithm/EndStonePacking.hpp
---

## 問題

異なる整数座標の石の列に対し、端の石1個を残りの両端の厳密な内側の空所へ移す。全体が連続になるまでの最少・最多手数を求める。

## API

`end_stone_packing(positions)` は最少手数と最多手数の対を返す。

石は3個以上。完成後は一手も動かせない。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

最多手数は最初にどちらの端を捨てると多く穴が残るかで決まる。最少手数は N 個の連続座標内に残す石を最大化する。ただし N−1 個が連続して一方に偏る場合、遠い最後の石だけを隣に置くことはできず2手かかる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EndStonePacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [a,b]=end_stone_packing({7,4,9}); assert(a==1 && b==2);
}
~~~
{% endraw %}
