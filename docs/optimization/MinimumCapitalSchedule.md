---
title: 取引を完遂するための最小初期資金
documentation_of: ../../daily/optimization/MinimumCapitalSchedule.hpp
---

各取引での先払い額と、その直後に得る還元額が与えられる。全取引を並べ替え、途中で残高が負にならないために必要な初期資金を最小にする。

## API

- `minimum_capital_schedule(transactions)`：各取引は `CapitalTransaction{payment,cashback}`。最小初期資金 `capital` と元の取引の0始まり番号を並べた実行順 `order` を返す。空なら `capital=0`、`order` は空。

## 使用例

初期資金6で取引1から始めると、還元後に残高が8になり、取引0の支払いができる。

~~~cpp
#include "daily/optimization/MinimumCapitalSchedule.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const CapitalTransaction trades[]{ {8,1}, {3,5}};
    const auto r = minimum_capital_schedule(trades);
    assert(r.capital == 6 && r.order[0] == 1 && r.order[1] == 0);
}
~~~

## 制約（適用条件）

- 先払い額・還元額はそれぞれ符号なし64ビット。全先払い額の合計がその型に収まらなければ、最適値の大小に関係なく `std::overflow_error`。還元額の合計には上限を置かず、残高の累積も計算しない。
- 残高が減らない取引を先払い額の昇順、その後に残高が減る取引を還元額の降順で実施する。各組でソートのキーが同値なら元の入力順を保つ。後ろから次に必要な残高を計算する。$N\ge2$ で時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ は定数時間。
