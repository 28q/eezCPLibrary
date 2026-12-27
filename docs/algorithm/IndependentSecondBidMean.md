---
title: 独立な整数一様入札の次点落札額の期待値を求める
documentation_of: ../../daily/algorithm/IndependentSecondBidMean.hpp
---

各人が自分の閉区間から一様・独立に一つの整数を出す。落札額は大きい方から二番目で、最高値が同額二人ならその値を落札額とする。 落札額の期待値を返す。

## API

`independent_second_bid_mean(ranges)`。二人以上、各上限・下限は非負32ビット、全体の値幅は10万以下。

~~~cpp
#include "daily/algorithm/IndependentSecondBidMean.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {2,2},{4,4},{4,4} };assert(independent_second_bid_mean(a)==4);
}
~~~

## 正当性と計算量

落札額が $x$ 以上である確率は、少なくとも二人が $x$ 以上となる確率。各人を順に導入して、達成人数0・1・2以上の三状態の確率を更新する。整数値の裾確率を足すと期待値になる。

人数 $N$、全入札範囲の幅 $W$ で時間 $O(N(W+1))$、空間 $O(1)$。long doubleによる数値計算。
