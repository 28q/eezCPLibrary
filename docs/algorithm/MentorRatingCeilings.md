---
title: 本人を除いて評価の倍率条件を満たす指導者の最高評価を全員分求める
documentation_of: ../../daily/algorithm/MentorRatingCeilings.hpp
---

各人に非負の評価がある。人 $i$ の指導者は自分以外で、評価が本人の $K$ 倍以下ならよい。同じ指導者は何人でも指導できる。 各人について評価最大の適格な指導者の元番号、いなければ解なしを返す。

## API

`mentor_rating_ceilings(ratings,k=2)`。評価と倍率は32ビット非負。最高評価同点ならいずれの番号もよい。

~~~cpp
#include "daily/algorithm/MentorRatingCeilings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,3,3}; auto p=mentor_rating_ceilings(a); assert(!p[0] && p[1]==2 && p[2]==1);
}
~~~

## 正当性と計算量

評価と元番号を整列し、本人の評価の $K$ 倍を超える最初の位置を二分探索する。直前が本人であればもう一つ前を選ぶ。この二候補で適格集合の最大評価に必ず届く。

時間 $O(N\log N)$、空間 $O(N)$。
