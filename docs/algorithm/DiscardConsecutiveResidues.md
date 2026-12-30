---
title: 隣接剰余の削除列で残る値の総和を最小化
documentation_of: ../../daily/algorithm/DiscardConsecutiveResidues.hpp
---

最初は任意の札を捨てる。以後、直前が $x$ なら $x$ または $(x+1)\bmod M$ が描かれた札を一枚捨てられる。 残る札の値の和の最小値を求める。

## API

`minimum_residue_discard_remainder(cards,m)`。正の32ビット法、各札は $[0,M)$、総枚数は32ビット以内。

~~~cpp
#include "daily/algorithm/DiscardConsecutiveResidues.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,1,3,5,5}; assert(minimum_residue_discard_remainder(a,6)==3);
}
~~~

## 正当性と計算量

値のない剰余を飛び越せないので、捨てられるのは円環上の一つの連続成分内だけ。一成分は先頭から各値を使い切って一周未満で全て捨てられる。整列して線形の成分重みを集計し、両端が $0,M-1$ のときだけ結合する。

時間 $O(N\log N)$、空間 $O(N)$。
