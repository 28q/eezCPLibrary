---
title: 供給が需要に追いつく最小の整数価格を求める
documentation_of: ../../daily/algorithm/MarketClearingPrice.hpp
---

売り手は提示価格が希望売値以上なら 1 個売り、買い手は提示価格が希望買値以下なら 1 個買う。市場全体が同じ非負整数価格を提示する。 供給数が需要数以上となる最小価格を求める。

## API

`smallest_clearing_price(asks,bids)`。各しきい値は非負32ビット、結果は64ビット（買い手全員が撤退するために最大希望買値に 1 を足す場合がある）。

~~~cpp
#include "daily/algorithm/MarketClearingPrice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{4,7},b{5,8}; assert(smallest_clearing_price(a,b)==6);
}
~~~

## 正当性と計算量

価格の上昇で供給は減らず需要は増えない。各売値 $s_i$ と各買値 $b_i+1$ は、供給−需要を 1 増やす事象である。価格 0 未満の差を $-M$ とみなすと $M$ 個目の事象価格で初めて差が非負となる。買い手 0 人の場合は初めから 0。

参加者数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
