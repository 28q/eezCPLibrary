---
title: 一定期間だけ毎日一人に知らせる集団の人数推移を求める
documentation_of: ../../daily/algorithm/DelayedSharingCohorts.hpp
---

初日に一人が情報を得る。知った日から $D$ 日後に毎日一人に知らせ始め、$F$ 日後に忘れてその日から知らせない。各日の新規人数、伝える人数、まだ覚えている人数を求める。

## API

`eez::daily::delayed_sharing_cohorts(n,delay,forget)`

各日を {newly_informed, active, informed} として順に返す。件数は $10^9+7$ で割る。 $N\ge0$、$1\le D<F$。新しい相手は全員異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、結果を含め $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DelayedSharingCohorts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=delayed_sharing_cohorts(6,2,4); assert(q.back().informed==5);
}
~~~

## 成立する理由

ある日の新規集団は、遅延後に送信者へ加わり、期限に達した日には送信者・保有者の両方から抜ける。この出入りを配列上の対応日から足し引きすると、翌日の新規人数を得る。

**関連問題：** [LC2327](https://leetcode.com/problems/number-of-people-aware-of-a-secret/)
