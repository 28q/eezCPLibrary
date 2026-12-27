---
title: 生産物を農場に再投資するか待つかを選び目標量への到達時刻を最小にする
documentation_of: ../../daily/algorithm/UpgradeCookieFarms.hpp
---

生産速度 $r$ で資源を得る。農場を同価格 $C$ で買うと速度が毎回 $F$ 増える。初期資源は0、売却は不可。 目標量 $X$ を同時に保有できる最短時間と、その農場購入数を返す。

## API

`upgrade_cookie_farms(cost,increase,target,initial_rate=2,limit=2000000)`。有限の正価格・正初期速度、非負増分・目標、各数は $10^9$ 以下。購入回数上限は精度や実行時間のため明示、超えると例外。

~~~cpp
#include "daily/algorithm/UpgradeCookieFarms.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=upgrade_cookie_farms(2,2,8); assert(p.farms==2 && p.time<3);
}
~~~

## 正当性と計算量

買う農場が決まっていれば、買える最も早い時刻に買うのが最適。現速度 $s$ でさらに一つ買う方が早い条件は $C/s+X/(s+F)<X/s$、すなわち $C<XF/(s+F)$。右辺は $s$ と共に減るので、買った手に利益がなくなった時点で止めてよい。

購入した農場数 $B$ に対し時間 $O(B+1)$、空間 $O(1)$。
