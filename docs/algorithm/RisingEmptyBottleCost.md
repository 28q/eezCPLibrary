---
title: 値上がりする空瓶交換で飲める本数をまとめて計算する
documentation_of: ../../daily/algorithm/RisingEmptyBottleCost.hpp
---

初めに満瓶があり、飲んでできた空瓶を所定本数渡せば新たな満瓶一本と交換できる。交換のたび次の要求本数が一定量増える。 飲める最大本数と交換回数を求める。永久に交換できる場合は区別する。

## API

`rising_empty_bottle_cost(initial,fee,step)`。全て非負32ビット、初回要求は1以上。有限なら `drinks,exchanges`、無限なら `nullopt`。

~~~cpp
#include "daily/algorithm/RisingEmptyBottleCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=rising_empty_bottle_cost(13,6,1); assert(z && z->drinks==15 && z->exchanges==2);
}
~~~

## 正当性と計算量

交換後に飲めば空瓶一つが戻る。$k$ 回交換すると累計消費は $k(f-1)+d k(k-1)/2$。各交換直後は空瓶を少なくとも一つ残す必要があり、累計消費が初期本数より小さいことが必要十分。単調性から二分探索する。初回要求1・値上げ0だけは初期瓶があれば無限。

時間 $O(\log(N+2))$、空間 $O(1)$。$N$ は初期本数。
