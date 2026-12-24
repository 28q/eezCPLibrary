---
title: 同色のみの分割不可注文を在庫から満たす
documentation_of: ../../daily/algorithm/MonochromeOrderFulfillment.hpp
---

色別の在庫と顧客別の注文個数がある。各人への品は単一色に限るが、ある色を複数人へ配ってもよい。 全注文を満たせるか判定する。

## API

名前空間は `eez::daily`。`monochrome_orders_possible(stock,orders)`。正の注文が 16 件を超えると `length_error`。在庫は一部余ってよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MonochromeOrderFulfillment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(!monochrome_orders_possible(A{4,4},A{3,3,2}));
}
~~~

## 正当性と計算量

顧客の部分集合 $S$ に必要な数量和を前計算する。一色の処理では、担当する顧客集合 $T$ の数量が在庫以下なら、以前充足した集合 $S$ と不交なら $S\cup T$ を充足できる。正の注文数を $m$ とすると使う色は高々 $m$。従って大きい側 $m$ 色のみ残してよい。

色数 $D$、正の注文数 $m$ として時間 $O(D\log D+m3^m)$、追加空間 $O(D+2^m)$。
