---
title: 最長の脚が全体の過半数になるよう、脚を取り除く費用を最小にする
documentation_of: ../../daily/algorithm/LongestLegMajorityRemoval.hpp
---

各脚に長さと取り外し費用がある。少なくとも一本を残し、残した最長の長さを持つ脚が残存本数の半分を厳密に超えるようにする。 最小費用と達成する最長の長さを返し、空なら解なし。

## API

`longest_leg_majority_removal(legs)`。長さと費用は32ビット非負、100万本まで。

~~~cpp
#include "daily/algorithm/LongestLegMajorityRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,8},{2,5},{2,6},{3,4} }; assert(longest_leg_majority_removal(a)->first==4);
}
~~~

## 正当性と計算量

最長値を固定するとより長い脚は全て除く。同長は全て残すのが最適で、短いものから残せるのは同長本数より一つ少ない数まで。超過本数ぶんの安い脚を取り除く費用を、短い脚の費用順に件数・総額を管理するFenwick木で求める。

時間 $O(N\log N)$、空間 $O(N)$。
