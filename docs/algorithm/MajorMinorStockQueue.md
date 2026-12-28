---
title: 多い側・少ない側の在庫を一つ取る二種類の客を全員受け入れられるか判定する
documentation_of: ../../daily/algorithm/MajorMinorStockQueue.hpp
---

二種類の在庫があり、各客は現在の多数側か少数側のどちらか決まった側から一つ取る。同数時には両タイプが異なる側を選ぶ。 客を並べ替えて全員に渡せるかを返す。

## API

`major_minor_stock_queue(a,b,major,minor)`。各数 $10^{18}$ 以下。

~~~cpp
#include "daily/algorithm/MajorMinorStockQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(major_minor_stock_queue(1,4,4,1));
}
~~~

## 正当性と計算量

少数側を取るたび、二在庫の小さい方は必ず1減る。多数側を取っても小さい方は増えない。従って少数側の人数は初期の少ない在庫以下である必要がある。その全員を先に通し、多数側を後にすれば残り条件は総数だけ。

時間・空間 $O(1)$。
