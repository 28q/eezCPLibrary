---
title: 価格しきい値付き割引券を 1 商品 1 枚ずつ配る
documentation_of: ../../daily/algorithm/ThresholdVoucherAssignment.hpp
---

各商品の価格と、各券の使用可能な最低価格・割引額が与えられる。券は 1 回限りで、1 商品に高々 1 枚使える。 全品の最小支払額を求める。

## API

名前空間は `eez::daily`。`minimum_voucher_checkout(prices,minimum,discount)`。券数不一致・割引額が最低価格を超える入力は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ThresholdVoucherAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_voucher_checkout(A{100,120},A{80,110},A{30,70})==120);
}
~~~

## 正当性と計算量

安い商品から順に、この価格で使える割引券を追加し、最も割引の大きい券を使う。後でその券を使う解でも、先に使い、もともと早い側に割り当てていた券と交換できる。安い商品で有効な券は高い商品でも有効なので、損はしない。

商品・券の合計数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
