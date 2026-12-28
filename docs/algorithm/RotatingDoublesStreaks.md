---
title: 二対二の交代戦で得点側の列を再生し、最長連続得点の人数組を求める
documentation_of: ../../daily/algorithm/RotatingDoublesStreaks.hpp
---

二色のチームが前後二人で対戦し、控えは一列に並ぶ。得点側は前後を交換し、失点側は後衛が列末へ、前衛が後衛へ、列先頭が新前衛へ移る。 最多連続得点数と、それを達成した組を発生順に返す。組内は現チームに入った順、同じ組の別の連続記録も区別する。

## API

`rotating_doubles_streaks(players,sides)`。5人以上。0,1は両色の最初の前衛、2,3は後衛、残りは控え。sidesは0または1。

~~~cpp
#include "daily/algorithm/RotatingDoublesStreaks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>s{0,0,1};auto z=rotating_doubles_streaks(5,s);assert(z.streak==2 && z.teams[0].first==0 && z.teams[0].second==2);
}
~~~

## 正当性と計算量

役割と、そのチームへの配属順を別々に保持する。得点側は配属順不変、失点側の新しい組では元前衛が先着者。得点側が切り替わると一つの連続区間が終わり、その開始時に記録した組で長さを比較できる。

選手数 $N$、得点数 $Q$ に対して時間 $O(N+Q)$、空間 $O(N+Q)$。
