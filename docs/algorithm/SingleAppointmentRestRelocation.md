---
title: 予定日を一つ動かして各予定直前の最短休みを延ばす
documentation_of: ../../daily/algorithm/SingleAppointmentRestRelocation.hpp
---

異なる日に一件ずつ予定がある。高々一件を空き日のどこかに移した後、各予定の直前にある連続した空き日数の最小を最大化する。

## API

`eez::daily::single_appointment_rest_relocation(days,horizon)`

最大化した休み日数、動かす元の添字と新しい日。変更なしは添字 −1。 予定日は $1\ldots D$ 内の厳密増加列で非空。最終予定後の空きは目的値に含めない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleAppointmentRestRelocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_appointment_rest_relocation({3,5,9},12); assert(p.rest==2);
}
~~~

## 成立する理由

元の最短休みを改良するには、その両端の予定のいずれかを取り除く必要がある。各候補について残った予定間へ入れるなら中央、最後へ入れるなら期限日が最適。前後の最小休みを累積して全候補を走査する。

**関連問題：** [CF1650E](https://codeforces.com/contest/1650/problem/E)
