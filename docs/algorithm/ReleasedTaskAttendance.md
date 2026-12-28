---
title: 周期的に解禁される課題と登校日の得点から、目標に必要な最少日数を求める
documentation_of: ../../daily/algorithm/ReleasedTaskAttendance.hpp
---

日数 $N$。第1日から一定間隔で課題が一つ解禁され、以後の日まで繰り越せる。出席した日は授業点を得て、未完課題を一日上限まで提出できる。 指定得点に達する最少出席日数を返す。到達不能なら解なし。

## API

`released_task_attendance(days,goal,lesson,task,period=7,slots=2)`。日数10億以下、点と期間・一日上限は非負32ビット、期間は正。

~~~cpp
#include "daily/algorithm/ReleasedTaskAttendance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(released_task_attendance(14,21,1,10)==1);
}
~~~

## 正当性と計算量

固定した出席日数なら全て後ろに寄せても使える課題は減らない。最後の $d$ 日は、全解禁数 $R$ と $d$ 日の提出枠の小さい方を消化できる。毎日の新規解禁は一件以下なので、枠が正なら期限間際の未解禁による枠不足が生じない。得点閾値を初めて満たす日数を二分探索する。

時間 $O(\log(N+2))$、空間 $O(1)$。
