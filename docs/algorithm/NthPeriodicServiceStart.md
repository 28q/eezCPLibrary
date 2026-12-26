---
title: 同時に開いた周期窓口で指定番の客が呼ばれる時刻と担当を求める
documentation_of: ../../daily/algorithm/NthPeriodicServiceStart.hpp
---

全窓口は時刻0から休まず、窓口ごとの固定時間で次の受付を始める。複数窓口が同時に空けば元の窓口番号が小さい順に待ち客を呼ぶ。 指定した一始まりの受付番号について、開始時刻と担当窓口を求める。

## API

`nth_periodic_service_start(periods,ordinal)` は `time,server` を返す。窓口は0始まり、周期・番号は正64ビット。窓口なしは `nullopt`。開始時刻が64ビットを超す場合は例外。

~~~cpp
#include "daily/algorithm/NthPeriodicServiceStart.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> p{10,5}; auto r=nth_periodic_service_start(p,5); assert(r && r->server==1 && r->time==10);
}
~~~

## 正当性と計算量

時刻 $t$ までの窓口ごとの受付開始数は $1+\lfloor t/p_i\rfloor$。これらの和が希望番号以上になる最初の時刻を二分探索する。その直前までの人数を除き、時刻 $t$ に受付を開始する窓口を番号順に数えて該当者を特定する。

64ビット時刻では時間 $O(N)$（二分探索は最大64回）、空間 $O(1)$。
