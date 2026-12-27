---
title: 各人を直線上で一歩まで動かして、使う家の数の最小と最大を求める
documentation_of: ../../daily/algorithm/OneStepOccupiedHouses.hpp
---

各人は整数座標の家に住み、独立に左隣・元の家・右隣から移転先を選ぶ。人数に制限はない。 少なくとも一人住む家の最小数と最大数を返す。

## API

`one_step_occupied_houses(positions)`。符号付き32ビット座標。範囲外への一歩も許し、空列で両方0。

~~~cpp
#include "daily/algorithm/OneStepOccupiedHouses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,4,4}; auto [lo,hi]=one_step_occupied_houses(a); assert(lo==2 && hi==4);
}
~~~

## 正当性と計算量

位置を昇順に走査する。最小化では直前に選んだ座標が届かないときに限り、許容区間の右端を選ぶ。この選択なら次の区間を最も多く覆える。最大化では各区間で直前に割り当てた異なる座標より右にある最左の空き座標を採る。左端・右端がともに非減少なので、最適な異なる家への割当をこの選択に交換できる。

時間 $O(N\log N)$、空間 $O(N)$。
