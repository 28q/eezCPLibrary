---
title: 指値と数量の制約付き動的注文マッチング
documentation_of: ../../daily/algorithm/LiveLimitOrderBook.hpp
---

売り・買い・指値・数量を持つ注文が一つずつ到着する。買いは指値以下の最安売り、売りは指値以上の最高買いと、双方の残量の小さい方だけ約定する。 各注文の成立数量、残りの注文総量と最良気配を求める。

## API

`LiveLimitOrderBook` の `submit(side,price,amount)` は当該注文の成立数量を返す。`outstanding(), best_bid(), best_ask()` を提供。全数量は64ビット。板は価格別に集約し、同一値段の注文者を区別しない。更新前残量と新規量の和は64ビット以下。

~~~cpp
#include "daily/algorithm/LiveLimitOrderBook.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LiveLimitOrderBook b; using S=LiveLimitOrderBook::Side; b.submit(S::sell,6,4); assert(b.submit(S::buy,7,3)==3 && b.outstanding()==1 && b.best_ask()==6);
}
~~~

## 正当性と計算量

約定可能な最良価格から在庫を減らす。最良価格ですら指値外なら他の価格でも不可能。未成立分を同側の価格に加える。注文ごとに部分約定は高々1回、完全約定した価格の削除回数は追加回数以下。

注文数 $Q$ に対し全処理 $O(Q\log Q)$、空間 $O(Q)$。最良気配・残量は $O(1)$。
