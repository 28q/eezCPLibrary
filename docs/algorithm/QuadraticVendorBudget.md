---
title: 種類ごとに代金が個数の二乗に比例する市場で予算内の総個数を最大化する
documentation_of: ../../daily/algorithm/QuadraticVendorBudget.hpp
---

種類 $i$ の商品を $k$ 個買う総額は $p_i k^2$。各商品の在庫は無限で、種類別に非負整数個を買う。 予算内の最大個数、支払額、そのときの種類別の購入数を返す。

## API

`quadratic_vendor_budget(prices,budget)`。基礎価格は正の32ビット、予算は $10^{18}$ まで。買える品がない場合や空入力も許す。

~~~cpp
#include "daily/algorithm/QuadraticVendorBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{1,2}; auto z=quadratic_vendor_budget(p,7); assert(z.units==3 && z.cost==6);
}
~~~

## 正当性と計算量

同じ種類の追加一個の価格は $p_i,3p_i,5p_i,\ldots$ で増えるため、全種類を通じて安い追加購入から順に取れる。限界価格 $t$ 以下を全部買った価格で二分探索し、最後は価格 $t+1$ の同率分から予算内だけを買う。積の丸めや浮動小数の平方根は使わない。

種類数 $N$、予算 $M$ に対し時間 $O(N\log(M+2))$、空間 $O(N)$。
