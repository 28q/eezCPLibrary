---
title: 一律値引き券を同じ商品にも適用して支払いを下げる
documentation_of: ../../daily/algorithm/ReusableFlatDiscount.hpp
---

各クーポンは 1 商品の価格を $X$ 減らすが、価格は 0 未満にならない。合計 $K$ 枚を同じ商品にも使える。 最少総支払額を求める。

## API

名前空間は `eez::daily`。`minimum_flat_coupon_total(prices,amount,limit)`。$X=0$ なら合計は変化しない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ReusableFlatDiscount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_flat_coupon_total(A{8,5,2},3,4)==4);
}
~~~

## 正当性と計算量

商品 $p$ のクーポン利得は $X$ が $\lfloor p/X\rfloor$ 個、その後に $p\bmod X$ が 1 個。まずすべての商品から満額 $X$ の機会を使う。それを使い切ってなお枚数があれば、残額を大きい順に消す。

商品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
