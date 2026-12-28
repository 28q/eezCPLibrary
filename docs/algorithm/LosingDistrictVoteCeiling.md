---
title: 勝利地区数の上限を守って集められる最多得票を求める
documentation_of: ../../daily/algorithm/LosingDistrictVoteCeiling.hpp
---

二候補が全票を分け、各地区で過半数を取った候補が勝つ。奇数の地区人口と獲得可能な地区数の上限を与える。 その上限を超えない最大総得票と、各地区における達成票数を返す。

## API

<code>losing_district_vote_ceiling(pop,win_limit)</code>。人口は正の奇数。上限を地区数以上にすれば全地区を獲得できる。

~~~cpp
#include "daily/algorithm/LosingDistrictVoteCeiling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{11,3,3};assert(losing_district_vote_ceiling(p,1).first==13);
}
~~~

## 正当性と計算量

負ける地区の得票上限は人口の半分の切り捨て。勝つ場合の増分は残りの全人口なので、増分の大きな地区から上限個を選ぶ。

時間 $O(N\log N)$、空間 $O(N)$。
