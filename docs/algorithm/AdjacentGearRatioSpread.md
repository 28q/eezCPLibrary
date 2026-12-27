---
title: 前後の歯車から得られる隣接ギア比の最大倍率を有理数で求める
documentation_of: ../../daily/algorithm/AdjacentGearRatioSpread.hpp
---

前側と後側の歯数候補から一つずつ選ぶ。得られる相異なる後歯数/前歯数を小さい順に並べる。 隣り合う二つの比の倍率の最大値を既約分数で返す。異なる比が二つ未満なら解なし。

## API

`adjacent_gear_ratio_spread(front,rear)`。各歯数1〜10000、前後の組は100万以下。

~~~cpp
#include "daily/algorithm/AdjacentGearRatioSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{2,4},b{2};auto s=adjacent_gear_ratio_spread(a,b);assert(s->first==2 && s->second==1);
}
~~~

## 正当性と計算量

歯数を交差乗算して比を浮動小数点なしで整列し、隣接する異なる比の商だけを比較する。四つの歯数の積が64ビットに収まるので倍率間の比較にも丸めがない。

組数 $T$ に対し前後の入力数を $F,R$ として時間 $O(F+R+T\log(T+1))$、空間 $O(T)$。
