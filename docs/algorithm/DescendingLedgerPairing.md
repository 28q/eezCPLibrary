---
title: 取り除いたペアの大きい値を次の目標和にする
documentation_of: ../../daily/algorithm/DescendingLedgerPairing.hpp
---

正の整数の袋を二個ずつ消す。最初の目標和は自由。以後は直前に消した二個の大きい方を次のペアの和とする。 空にできるか判定し、可能なら実際の消去列を返す。

## API

`descending_ledger_pairs(values)` は消去順の重さの組か `nullopt`。空入力は空の成功列、奇数個は不可能。0 は `invalid_argument`。

~~~cpp
#include "daily/algorithm/DescendingLedgerPairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,2,3};
    auto p=descending_ledger_pairs(a);
    assert(p && p->size()==2);
}
~~~

## 正当性と計算量

正の値を二個消すと次の目標和は必ず小さくなる。残る最大値を今消さずに後回しにすると、次の目標和はその最大値以下となり、後から正の相棒を選べない。よって毎回最大値が必要。初手の相棒だけ全て試し、次からは残る最大値と現目標和で相棒が一意に決まる。

入力個数 $N$ に対して時間 $O(N^2\log N)$、追加空間 $O(N)$。
