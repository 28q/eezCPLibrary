---
title: 人数を前日以上二倍以下に増やし、延べ人数を目標にする最短計画を求める
documentation_of: ../../daily/algorithm/DoublingRosterTotalPlan.hpp
---

初日は一人。翌日の人数は今日の人数以上かつその二倍以下の任意の整数にできる。初日を含む人数総和を $N$ にする。 日数が最少の、初日を含む人数列を返す。

## API

`doubling_roster_total_plan(n)`。正の32ビット延べ人数。

~~~cpp
#include "daily/algorithm/DoublingRosterTotalPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=doubling_roster_total_plan(9);assert(v.size()==4 && v[0]+v[1]+v[2]+v[3]==9);
}
~~~

## 正当性と計算量

追加 $d$ 日の最大延べ人数は $2^{d+1}-1$ なので、この上限が目標以上となる最小の $d$ を使う。残日数を $s$、残り合計を $R$ とし、次の人数を $\min(2c,\lfloor R/s\rfloor)$ にする。前者なら残りの最大容量を保つ。後者なら、その人数を保ち終盤だけ1増やせば余りを吸収できる。

時間・出力空間 $O(\log N)$。
