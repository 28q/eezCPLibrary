---
title: 能力別の作業員を固定費で雇い、全作業を終える最少日数を求める
documentation_of: ../../daily/algorithm/FixedFeeDeadlineRecruitment.hpp
---

各仕事に必要能力がある。作業員は一度だけ費用を払って雇い、保有能力以下の仕事を一日一件担当できる。日ごとに全員が並行に働く。 予算内で全仕事を終える最少日数と、仕事ごとの担当者を返す。不可能なら解なし。

## API

`fixed_fee_deadline_recruitment(tasks,workers,budget)`。workersは(能力,固定費)、両者の件数各100万以下。

~~~cpp
#include "daily/algorithm/FixedFeeDeadlineRecruitment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{3,1,2};std::vector<std::pair<std::uint32_t,std::uint32_t>>w{ {3,1},{1,1} };assert(fixed_fee_deadline_recruitment(a,w,2)->days==2);
}
~~~

## 正当性と計算量

期限 $D$ を固定して仕事を難しい順に $D$ 件ずつ束ねる。束に必要な能力を持つ未採用者から最安を選ぶ。任意の最適割当で最難仕事の担当者に次の難しい仕事を集めることができ、より低費用の適任者との入れ替えも可能。残る仕事は全て易しいので束ごとの貪欲が成立し、期限を二分探索できる。

仕事数 $N$、作業員数 $M$ に対し時間 $O((N+M)\log(N+M+2)\log(N+2))$、空間 $O(N+M)$。
