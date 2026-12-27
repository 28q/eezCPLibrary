---
title: 同じ枚数の手札に分け、各人の好きな札の枚数に応じた総満足度を最大化する
documentation_of: ../../daily/algorithm/FavoriteLabelHandAllocation.hpp
---

各人が好きなラベルを一つ持つ。全ての札を一人あたり同じ $K$ 枚に分け、好きな札が $j$ 枚なら共通の非減少満足度 $h_j$ を得る。 総満足度の最大値を返す。手札順は区別しない。

## API

`favorite_label_hand_allocation(cards,favorites,joy)`。joy[0]=0を含み、$K\le10$、人数500以下。総札数は $NK$。

~~~cpp
#include "daily/algorithm/FavoriteLabelHandAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,2,2},f{1,1},j{0,2,7};assert(favorite_label_hand_allocation(a,f,j)==7);
}
~~~

## 正当性と計算量

各ラベルでは、好きな人の手札枠と当該札の在庫の小さい側を全て使ってよい。余る札のラベルを好きな人はすでに満杯なので、別ラベルの残り枠に自由に詰められる。最初の $j$ 人に好きな札を合計 $s$ 枚渡す最適値を共通DPにし、ラベルごとの人数・供給で表引きする。

人数 $N$、種類数 $C$、同じラベルを好む最大人数 $M$ で時間 $O(NK\log(C+2)+M^2K^2)$、空間 $O(C+MK)$。
