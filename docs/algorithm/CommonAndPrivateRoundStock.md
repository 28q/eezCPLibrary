---
title: 共有箱と個人箱をすべて空にできる担当の巡回順を数える
documentation_of: ../../daily/algorithm/CommonAndPrivateRoundStock.hpp
---

担当者は自分の順に、共用か自分専用の箱から一つ消費する。途中で手を飛ばさず全在庫を使い切る。 条件を満たす巡回順の総数を、指定法で返す。

## API

`common_and_private_round_stock(pool,private_stock,mod=998244353)`。担当者1〜100万人、法は正の32ビット整数。

~~~cpp
#include "daily/algorithm/CommonAndPrivateRoundStock.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>s{2,0,0};assert(common_and_private_round_stock(2,s)==2);
}
~~~

## 正当性と計算量

総個数を人数で割ると全員の担当手数は商か商+1。専用在庫が手数以下の場合に限り専用を先に消費して残りを共有で埋められる。手数を一つ多く必要とする人を先頭の余り枠に置き、それ以外を残席に並べる。

時間 $O(N)$、空間 $O(1)$。
