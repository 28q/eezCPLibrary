---
title: 二成分の硬貨を重ねて指定半径に届く最少枚数を求める
documentation_of: ../../daily/algorithm/TwoDimensionalCoinRadius.hpp
---

硬貨は二つの非負成分を持つ。各種類を何枚でも選び、成分別に合計した座標を $(x,y)$ とする。  $x^2+y^2=R^2$ に届く最少枚数と使った硬貨の種類列を返す。

## API

`two_dimensional_coin_radius(coins,r,state_limit=4000000)`。`nullopt` は到達不能。0半径は空手順。成分0の硬貨も許す。$(R+1)^2$ 状態を確保できない上限では `length_error`。

~~~cpp
#include "daily/algorithm/TwoDimensionalCoinRadius.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> c{ {1,2},{2,2} }; auto p=two_dimensional_coin_radius(c,5); assert(p && p->size()==2);
}
~~~

## 正当性と計算量

原点から硬貨一枚を足す辺の重みは全て1。非負成分しか足さないため、既に目標円の外側の座標から円周には戻れず捨ててよい。内側の座標を幅優先に探索して最初に円周に届く経路が最短である。

硬貨種類数 $M$ として時間 $O((M+1)(R+1)^2)$、空間 $O((R+1)^2)$。
