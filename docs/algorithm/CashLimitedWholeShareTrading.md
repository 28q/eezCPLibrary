---
title: 既知の価格列を整数個ずつ売買して最終現金を最大化する
documentation_of: ../../daily/algorithm/CashLimitedWholeShareTrading.hpp
---

各日の単価が既知の一品を手数料なしで何個でも売買できる。現金も保有数も負にできず、保有上限がある。 最後に全て売却したときの最大現金を返す。

## API

`cash_limited_whole_share_trading(prices,initial,cap)`。正の32ビット価格。最終現金が64ビットを超える場合は例外。

~~~cpp
#include "daily/algorithm/CashLimitedWholeShareTrading.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{3,5,2,4};assert(cash_limited_whole_share_trading(p,5,2)==11);
}
~~~

## 正当性と計算量

今の価格で評価した資金を固定すると、翌日の価値は保有数と価格差の積だけ変わる。上昇の前だけ、買える範囲で最大に保有する。より多くの資金なら少ない資金で取れる全ての行動を真似できる。

時間 $O(N)$、空間 $O(1)$。
