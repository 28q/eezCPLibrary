---
title: 高額面優先で引出し、端数が残れば在庫を変更しない券売機を扱う
documentation_of: ../../daily/algorithm/GreedyCashMachine.hpp
---

額面ごとに紙幣の枚数を預け入れられる。引出しは高額面から残額以下の最大枚数を使う規則に従い、後戻りしない。 各引出しの採用枚数を返し、失敗時は全在庫をそのまま保つ。

## API

`GreedyCashMachine(denominations)` は狭義昇順の正額面を受ける。`deposit(counts)`、`withdraw(amount)`、`stock()`。金額・枚数は非負64ビット。

~~~cpp
#include "daily/algorithm/GreedyCashMachine.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    GreedyCashMachine m({3,4}); std::vector<std::uint64_t> s{2,1}; m.deposit(s); assert(!m.withdraw(6) && m.stock()==s && m.withdraw(4));
}
~~~

## 正当性と計算量

残高を仮に減らすのではなく、額面の大きい順に $\min(在庫,\lfloor 残額/額面\rfloor)$ 枚を一時配列に記録する。残額が0である場合だけ全在庫に反映する。この規則は最適な釣銭探索とは異なり、別の組合せで払えても失敗しうる。

額面数 $D$ に対して預入・引出しは時間 $O(D)$、在庫と仮計画の空間 $O(D)$。
