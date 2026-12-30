---
title: 整数を分割して下位半数の和を最大化（異なる元要素は混合不可）
documentation_of: ../../daily/algorithm/CededBerryBaskets.hpp
---

木ごとに果実数がある。偶数 $K$ 個の籠に分け、同じ籠に異なる木の果実は入れない。取り残し・空の籠を許す。 中身の大きい $K/2$ 籠を相手に渡したあとの個数を最大化する。

## API

`after_ceding_largest_baskets(trees,k)` は残る個数。果実数は32ビット非負整数、$K$ は正偶数。最大個数 $V$ が小さい場合向け（公式は $V\le1000$）。

~~~cpp
#include "daily/algorithm/CededBerryBaskets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{9,9,9}; assert(after_ceding_largest_baskets(a,4)==9);
}
~~~

## 正当性と計算量

渡す籠の最小個数を $t$ と決める。その $K/2$ 籠を $t$ まで減らしても取り分は変わらない。各木を上限 $t$ の下でできる限り $t$ ずつ詰め、端数を一つ作ると、どの本数の上位籠の合計も最大になる（各木の上位 $j$ 籠は $jt$ と木の総数を超えない）。満杯が半数以上作れる $t$ に対し、上位 $K$ の和から $tK/2$ を引く。$t=0$ の取り分は 0。

木数 $N$、木ごとの最大果実数 $V$ に対し時間 $O(N+VN\log(N+2))$、空間 $O(N)$。
