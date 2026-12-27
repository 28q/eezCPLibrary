---
title: 今日の試合数の上限を守って今日と通算の二つの勝率を同時に実現する
documentation_of: ../../daily/algorithm/DailyCareerPercentages.hpp
---

今日少なくとも一試合、多くても $N$ 試合行う。今日の勝率と過去を含む通算勝率がそれぞれ指定した整数パーセントにぴったり一致する必要がある。 実現できる勝敗数の一例を今日と過去に分けて返す。

## API

`daily_career_percentages(limit,today_pct,overall_pct)`。両率は0..100。勝敗数は今日・通算とも整数で、解がなければ `nullopt`。

~~~cpp
#include "daily/algorithm/DailyCareerPercentages.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=daily_career_percentages(4,75,50); assert(z && z->today_wins==3 && z->past_losses==2);
}
~~~

## 正当性と計算量

今日の最少試合数は既約分母 $100/\gcd(P,100)$。これが上限以下ならこの件数を使ってよい。通算の勝敗の基礎ブロックを既約比から作り、今日の勝数と敗数の両方を含めるまで整数倍する。通算でゼロの側が今日正数なら不可能。

定数時間・定数空間（率は0..100）。
