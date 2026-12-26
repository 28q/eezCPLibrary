---
title: 最寄りの休日までの距離で決まる週の生産量を最大化
documentation_of: ../../daily/algorithm/CyclicHolidayProductivity.hpp
---

円環の曜日のうち一日以上を休日にする。平日の生産量は最も近い休日までの距離 $d$ に応じて $A_d$、休日は零のとき、一週間の総生産量を最大化する。

## API

`eez::daily::cyclic_holiday_productivity(a)`

最大総量とそれを実現する休日の添字列。 長さ $N\ge1$。配列の `a[d-1]` が距離 $d$ の報酬。負の報酬も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicHolidayProductivity.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cyclic_holiday_productivity({10,10,1,1,1,1,1}); assert(p.production==50);
}
~~~

## 成立する理由

回転対称なので曜日零を休日と固定できる。休日間の距離を $g$ とすると間の平日報酬の列は左右対称であり、両端間の報酬のみで決まる。長さの総和 $N$ を満たす区切りについて最適値をDPで取り、親から休日を復元する。

**関連問題：** [ABC285E](https://atcoder.jp/contests/abc285/tasks/abc285_e)
