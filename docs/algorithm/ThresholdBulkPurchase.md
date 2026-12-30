---
title: 累計選択数閾値で単価が下がる全要素選択の最小費用
documentation_of: ../../daily/algorithm/ThresholdBulkPurchase.hpp
---

商品 $i$ を $q_i$ 個ずつ買う。購入済み総個数が $b_i$ に達する前は単価 2、以降は単価 1。 全在庫を買う最小総額を求める。

## API

名前空間は `eez::daily`。`minimum_threshold_purchase_cost(quantity,threshold)`。長さ不一致は `invalid_argument`。1 個ずつ購入し、値下がりの判定は購入直前。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ThresholdBulkPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_threshold_purchase_cost(A{2,2},A{0,3})==5);
}
~~~

## 正当性と計算量

既に割引の品は高くならないので即購入する。割引品がない間は何かを単価 2 で買う必要がある。このとき最大のしきい値の商品を選んでよい。別商品を早く高値で買い、より大きなしきい値の商品を後で買う順を入れ替えても、後で買う品が値下がりしにくくなることはない。昇順の左右端を使い、必要な個数だけまとめて処理する。

品種数 $D$ として時間 $O(D\log D)$、追加空間 $O(D)$。
