---
title: 指定日のリセットと自由な減算・完了印で全項を終える最初の日
documentation_of: ../../daily/algorithm/ScheduledResetMarkDeadline.hpp
---

非負カウンターと日ごとのリセット可能な添字がある。一日で任意の正値を 1 減らす、当日指定の値を 0 にする、任意の 0 を完了扱いにする、または待つ。全項を完了できる最小日数を求める。

## API

`eez::daily::scheduled_reset_mark_deadline(counters,calendar)`

可能なら必要日数、全日を使っても不可能なら nullopt。 calendar は 0 始まりの添字または -1。完了日が指定される LC3048 とは異なる。空列の日数は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $D$ 日について $O(N+D\log(D+2)\log(N+2))$ 時間、$O(N+D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ScheduledResetMarkDeadline.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(scheduled_reset_mark_deadline({3,2,3},{0,2,1,1,1,1,2})==6);
}
~~~

## 成立する理由

リセットは各添字の最初の許可日が最善で、後日に一日分の印が必要。各接尾辞で選ぶリセット数はその日数の半分以下であれば、印を後ろから対応付けられる。日を逆に見て上限超過時に最も節約の小さい候補を外し、期限の可否を二分探索する。

**関連問題：** [LC3049](https://leetcode.com/problems/earliest-second-to-mark-indices-ii/)
