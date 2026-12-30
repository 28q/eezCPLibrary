---
title: 多重集合への一括挿入と最大・最小要素の同時削除による差の総和
documentation_of: ../../daily/algorithm/DailyReceiptExtrema.hpp
---

営業日ごとに伝票を追加する。その時点で残っている伝票の最大額と最小額を一枚ずつ除き、その差を支払う。残りは翌日に持ち越す。 日別の支払差と総額を返す。精算時に伝票が二枚未満なら解なし。

## API

`daily_receipt_extrema(days)`。各日の入金列と各額は非負32ビット。日の上限100万。同額の二枚も精算できる。

~~~cpp
#include "daily/algorithm/DailyReceiptExtrema.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> d{ {1,8,10},{5} }; auto z=daily_receipt_extrema(d); assert(z && z->total==12);
}
~~~

## 正当性と計算量

金額順の多重集合が未精算の全伝票を表す。新しい伝票を加えて両端の一枚ずつを除けば、同額や過日の伝票も含めて規則通りである。

日数 $D$、伝票総数 $T$ で時間 $O((T+D)\log(T+1))$、空間 $O(T+D)$。
