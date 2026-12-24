---
title: 部分集合で全額を支払えるよう硬貨を追加する
documentation_of: ../../daily/algorithm/SubsetPaymentPatches.hpp
---

各額面を一度だけ使える手持ち硬貨と上限 $T$ に対し、正整数額面の硬貨を何枚か自由に追加できる。 全額 $1,\ldots,T$ に対応する最少枚数の追加硬貨そのものを返す。

## API

名前空間は `eez::daily`。`minimum_payment_patches(coins,T)` は追加する額面列（64 bit）。0 額面は無視する。$T=0$ は空列。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SubsetPaymentPatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_payment_patches(A{1,3},6)==std::vector<std::uint64_t>{2});
}
~~~

## 正当性と計算量

現状で $0$ から $s$ まで作れるとき、$s+1$ 以下の次の硬貨 $x$ があれば $s+x$ までつながる。なければ $s+1$ を作るため新硬貨が必須で、その額面を $s+1$ にするのが次の被覆終点を最大にする。これを順に選べば、同じ追加枚数のどの解にも被覆で劣らない。

硬貨数 $N$ に対し時間 $O(N\log N+\log T)$、追加空間 $O(N+\log T)$。 対数の引数は計算量表記では最低 2 とする。
