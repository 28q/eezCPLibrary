---
title: 一点ずつ購入・売却を選ぶ取引列の最大利益（複数保有可）
documentation_of: ../../daily/algorithm/OneUnitDailyInventoryTrades.hpp
---

価格列に対して各日、購入・売却・休みのいずれか一つを選ぶ。一回の売買は一口、空売り不可、同時保有数は無制限として最終利益を最大化する。

## API

`eez::daily::one_unit_daily_inventory_trades(prices)`

最大利益と、各日の操作（購入 `-1`、休み `0`、売却 `1`）。最後の保有数は零。 価格は非負整数。初期保有零、購入の資金制約なし。単一ポジションの売買DPとは異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneUnitDailyInventoryTrades.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_unit_daily_inventory_trades({1,1,10,10}); assert(p.profit==18 && p.action[0]==-1);
}
~~~

## 成立する理由

各保有数で可能な最大現金を並べると、保有を一口増やす限界費用は昇順になる。価格 $p$ の日を追加する三遷移（売る・不変・買う）は、最安限界費用が $p$ 未満ならその差を受け取ってその枠を $p$ に置換し、さらに $p$ の枠を一つ加える更新に一致する。差を受け取るたび過去の枠の日の操作を一段買い側に、今日を売り側に直すと、保有が負にならない実現列になる。

**関連問題：** [ABC250G](https://atcoder.jp/contests/abc250/tasks/abc250_g)
