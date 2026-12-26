---
title: 設備を賃貸に回すか生産物を有限の注文に売る
documentation_of: ../../daily/algorithm/RentOrSellYield.hpp
---

設備ごとに非負生産量があり、設備をまるごと貸すと一つの賃貸オファーの代金を得る。貸さなかった全設備の生産物は、単価と最大数量のある買い注文に分けて販売できる。 賃貸料と売上の総和の最大値を求める。

## API

`maximum_rent_or_sell(yields,bids,rents)`。各 `YieldBid{units,price}` は32ビット数量と単価、設備・賃貸も各32ビット。各配列長は32ビット以内。最適値が64ビットを超える場合のみ `overflow_error`。部分的販売、売れ残り、賃貸しない選択を許す。

~~~cpp
#include "daily/algorithm/RentOrSellYield.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> yields{5,1},rents{6};
    std::vector<YieldBid> bids{ {5,2} };
    assert(maximum_rent_or_sell(yields,bids,rents)==16);
}
~~~

## 正当性と計算量

生産する台数 $i$ を決めると、生産量最大の $i$ 台を選んで損しない。余りの設備は高額の賃貸から選ぶ。販売は高単価から在庫を使い、$i$ が増えるたび追加生産分だけを現在の注文に流せばよい。

設備・注文・賃貸の合計数 $S$ に対し時間 $O(S\log S)$、追加空間 $O(S)$。
