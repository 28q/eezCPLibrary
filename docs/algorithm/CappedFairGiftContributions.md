---
title: 各人の支払上限を守り、共同購入代を最も均等に割り振る
documentation_of: ../../daily/algorithm/CappedFairGiftContributions.hpp
---

各人の支払上限と合計費用に対し、平均からの距離を大きい順に辞書順最小化する。 上限の大きい人、同額なら入力順を端数優先とした支払い内訳。足りなければ不可能を返す。

## API

<code>capped_fair_gift_contributions(cap,total)</code>。上限は非負32ビット。実現不能なら空の optional。

~~~cpp
#include "daily/algorithm/CappedFairGiftContributions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{1,4,4}; auto z=capped_fair_gift_contributions(c,6); assert(z && (*z==std::vector<std::uint32_t>{1,3,2}));
}
~~~

## 正当性と計算量

低い支払額を1増やして高い支払額を1減らす均等化は、両者の差が2以上なら距離の降順列を改善する。そこで水位まで上限で打ち切り、残った端数だけ優先順に配る。

時間 $O(N\log N)$、空間 $O(N)$。
