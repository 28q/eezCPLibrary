---
title: 半額と定額引きを品ごとに順序を選んで適用する
documentation_of: ../../daily/algorithm/OrderedDualDiscounts.hpp
---

各品には切り上げ半額と、価格が $K$ 以上のときの $K$ 引きをそれぞれ最大 1 回使える。同じ品で両方使うときの順は任意。 全体の使用上限 $A,B$ を守って合計価格を最小にする。

## API

`two_discount_minimum(prices,k,a,b)` は64ビット最小合計。各価格・$K$ は非負32ビット。入力総和は64ビット未満。DPのメモリは上限を品数でクリップして確保する。

~~~cpp
#include "daily/algorithm/OrderedDualDiscounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,8,3,19,3}; assert(two_discount_minimum(a,3,1,1)==23);
}
~~~

## 正当性と計算量

各品に対し何もしない、各一方、両方の最大 4 種の券消費量を検討する。両方なら順序を 2 通り試し、合法で最も安い値を使う。以後に影響するのは残存券数のみなので、使用数対ごとの最小費用が十分。

時間 $O(N(A+1)(B+1))$、空間 $O((A+1)(B+1))$。券が 0 枚でも入力を読む。
