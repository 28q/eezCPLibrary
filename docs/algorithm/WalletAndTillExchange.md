---
title: 有限の財布から支払い、釣銭も含めた受渡枚数を最小化する
documentation_of: ../../daily/algorithm/WalletAndTillExchange.hpp
---

客の額面別在庫と店が無制限に使える釣銭の額面が与えられる。買物額より多く渡しても、差額をすべて釣銭で受け取ればよい。 受け渡す総枚数の最小値と最適な支払額を求める。

## API

`wallet_till_exchange(wallet,till,price,budget=2000000)` の財布要素は `(額面,枚数)`。結果は `optional<(総枚数,支払額)>`。正額面のみ。財布の総額がDP上限を超える場合は不可能とせず `length_error`。

~~~cpp
#include "daily/algorithm/WalletAndTillExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> wallet{ {10,1} }; std::vector<std::uint32_t> till{1,2};
    auto p=wallet_till_exchange(wallet,till,8); assert(p && p->first==2 && p->second==10);
}
~~~

## 正当性と計算量

財布側は金額ちょうどを作る最少枚数を、各額面の在庫数を二進分割して 0/1 DP する。釣銭側は額面無制限の最少枚数 DP。すべての支払額 $w$ を試して財布での $w$ と店での $w-price$ の最少枚数を足すと、独立な二側の最適値になる。

財布総額 $S$・釣銭種類数 $D$・在庫数 $c_i$ に対し時間 $O((S+1)(D+\sum_i\log(c_i+2)))$、空間 $O(S+1)$。
