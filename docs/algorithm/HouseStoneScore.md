---
title: 円に触れる石のうち相手の最も近い石より遠くない自軍の個数を数える
documentation_of: ../../daily/algorithm/HouseStoneScore.hpp
---

二チームの同半径の円盤が平面上に置かれる。中心が原点の円に少しでも触れる円盤だけを対象にする。 各チームで相手のどの有効な円盤よりも遠くない円盤の個数を返す。

## API

`house_stone_score(house_radius,stone_radius,red,yellow)`。半径と座標絶対値は $10^9$ 以下。同距離なら相手より遠くないとして双方に数える。

~~~cpp
#include "daily/algorithm/HouseStoneScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,0},{3,0} }, b{ {2,0} }; auto r=house_stone_score(2,1,a,b); assert(r[0]==1 && r[1]==0);
}
~~~

## 正当性と計算量

円盤の中心と原点の距離が半径和以下なら有効。相手の有効な距離の最小値を求めて、自軍の有効な距離がそれ以下のものを数えればよい。距離は平方で比較し浮動小数点を使わない。

時間 $O(N+M)$、空間 $O(1)$。
