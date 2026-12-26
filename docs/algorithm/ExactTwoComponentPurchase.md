---
title: 二色の成分比を厳密に合わせて購入費を最小にする
documentation_of: ../../daily/algorithm/ExactTwoComponentPurchase.hpp
---

各セットは二色の顔料を非負量含み、購入価格がある。各セットは一度だけ使える。二成分量がともに正で指定した比率に一致するよう選ぶ。 実現できる最小購入額を返す。

## API

`exact_two_component_purchase(packs,ra,rb,span_limit=2000000)`。比の両項は正16ビット、セット量は各16ビット、価格は32ビット。合計偏差幅が上限を超すと `length_error`、不可は `nullopt`。

~~~cpp
#include "daily/algorithm/ExactTwoComponentPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TwoComponentPack>a{ {2,0,4},{0,3,6},{4,6,12} }; assert(exact_two_component_purchase(a,2,3)==10);
}
~~~

## 正当性と計算量

各セットの偏差を $d_i=a_i r_b-b_i r_a$ とおく。少なくとも一つ正量のセットを選んで偏差和を0にすることと目標比が同値。空の選択をDPに入れず、各セットの開始状態と既存の偏差から足した状態を別表に緩和する。

偏差幅 $W=1+\sum_i |d_i|$ として時間 $O(NW)$、空間 $O(W)$。
