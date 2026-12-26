---
title: 数字盤を三長方形に切って三つの和の積を最大化する
documentation_of: ../../daily/algorithm/ThreeRectangleSumProduct.hpp
---

非負の数字が並んだ盤を三つの空でない軸平行長方形に分け、それぞれに含まれる数字の和の積を最大化する。

## API

`three_rectangle_sum_product(digits)`。0–9 の文字盤。各辺50以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRectangleSumProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(three_rectangle_sum_product({"123"})==6);
}
~~~
{% endraw %}

## 正当性

三長方形による敷き詰めでは盤を貫く境界線が少なくとも一本ある。二本の平行な切れ目と、一本目の片側を垂直に切る四向きの全六形を列挙する。領域和は二次元累積和で得る。

## 計算量・制約

時間 $O(HW+H^2+W^2)$、空間 $O(HW)$。
