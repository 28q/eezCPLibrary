---
title: 周期正整数列から指定和の最短連続区間を求める
documentation_of: ../../daily/algorithm/PeriodicExactSumWindow.hpp
---

正整数列を無限に繰り返した列が与えられる。指定した和になる非空の連続区間のうち、最短のものを求める。

## API

`eez::daily::periodic_exact_sum_window(period,target)`

0 始まりの開始位相と長さを返す。最短が複数なら開始位相が最小、不可能なら nullopt。 周期は非空の正整数列。目標和は int64_t。0 以下の和は達成できない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicExactSumWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=periodic_exact_sum_window({2,1,4},10); assert(q && q->start==0 && q->length==5);
}
~~~

## 成立する理由

長さを完全な周期とそれ未満に分ける。正値のため残り部分の和は周期和未満で、完全周期の個数が割り算で確定する。あとは一周に満たない正の和の窓を尺取りで探す。

**関連問題：** [ABC384D](https://atcoder.jp/contests/abc384/tasks/abc384_d)
