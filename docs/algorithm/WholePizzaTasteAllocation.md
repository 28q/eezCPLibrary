---
title: 丸ごとでしか発注できない二種類の食事を最少個数に抑えた上で満足度を最大化する
documentation_of: ../../daily/algorithm/WholePizzaTasteAllocation.hpp
---

各人に必要な食数と二種類それぞれの一食の価値がある。どちらも一箱 $S$ 食入りで、箱ごとに一種類。各人の割当は種類間で分けられる。 最低箱数を購入する条件での最大価値、種類別箱数と各人の第一種類の割当量を返す。

## API

`whole_pizza_tastes(box_size,people)`。一人の食数・両価値・箱容量は100万以下、人数100万以下。箱容量は正。

~~~cpp
#include "daily/algorithm/WholePizzaTasteAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<PizzaTasteDemand>a{ {1,7,1},{1,1,4} }; auto z=whole_pizza_tastes(2,a); assert(z.first_boxes+z.second_boxes==1 && z.value==8);
}
~~~

## 正当性と計算量

自由配分では各人が価値の高い種類を選ぶ。その種類別注文の切り上げ合計が最少箱数を超える場合、いずれか一方の端数を他方へ移せば箱一つを減らせる。どんな最少箱配分も一方の端数以上を移すため、移すときの一食あたり損失の小さい人から振り替え、二通りの損失の小さい方を採る。

時間 $O(N\log N)$、空間 $O(N)$。
