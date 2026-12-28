---
title: 各店で買えるだけ買う人の総購入数を、二店以内の価格設定で指定する
documentation_of: ../../daily/algorithm/GreedyJewelStallPrices.hpp
---

予算 $N$ の客は、各店でその価格の品を買えるだけ買い、残金を持って次に進む。各店は正の整数価格で在庫無制限。 最終購入数を $K$ にする価格列を二店以内で返す。どんな店数でも不可能なら解なし。

## API

`greedy_jewel_stall_prices(n,k)`。非負64ビット、0個なら店を開かない。

~~~cpp
#include "daily/algorithm/GreedyJewelStallPrices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=greedy_jewel_stall_prices(7,4);assert(p && (*p)[0]==4);
}
~~~

## 正当性と計算量

価格1を最初に使えば $N$ 個。最初に購入する店の価格 $p\ge2$ と商・余り $q,r$ なら、総数は高々 $q+r\le\lceil N/2\rceil$（$r-1\le q(p-2)$）。この範囲の正の $K<N$ は、価格 $N-K+1$ で一個買わせ、価格1で残り $K-1$ 個を買わせるとよい。

時間・空間 $O(1)$。
