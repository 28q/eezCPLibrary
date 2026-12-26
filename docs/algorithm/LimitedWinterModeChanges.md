---
title: 寒冷日に必要な装備を日数上限内で最少交換する
documentation_of: ../../daily/algorithm/LimitedWinterModeChanges.hpp
---

毎日どちらかの装備を用い、負の気温の日だけ冬装備が必須。冬装備を使える総日数が $K$ 日以下のとき、初期夏装備からの最少交換回数を求める。

## API

`eez::daily::limited_winter_mode_changes(temperature,k)`

最少回数と、各日の冬装備の有無。不能なら nullopt。 最後に夏装備へ戻す必要はない。気温零は夏装備可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LimitedWinterModeChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=limited_winter_mode_changes({-1,2,-3,5},3); assert(p && p->changes==2);
}
~~~

## 成立する理由

寒冷日間の空白を全て冬装備で埋めると交換を二回省ける。同じ削減なら短い空白から使うのが最善。最後の空白だけは一回分の削減なので、内部をできるだけ埋めた残量で検討する。

**関連問題：** [CF747D](https://codeforces.com/contest/747/problem/D)
