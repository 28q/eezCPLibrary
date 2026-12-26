---
title: 三隅から右下へ各 N−1 手で集められる果実総量を最大化する
documentation_of: ../../daily/algorithm/ThreeCornerFruitTour.hpp
---

非負得点の正方形で左上・右上・左下の3人がそれぞれ N−1 手で右下へ向かう。左上は右・下・右下、右上は次の行の隣接3列、左下は次の列の隣接3行へ進む。重複セルは一度だけ数える。

## API

`three_corner_fruit_tour(a)`。各辺が等しく1以上、値は非負。最終セルはどの経路にも含まれても一度だけ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeCornerFruitTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(three_corner_fruit_tour({{1,2},{3,4}})==10);
}
~~~
{% endraw %}

## 正当性

N−1手で両座標を N−1 増やす左上の経路は主対角線に固定される。右上の人は終点到達のため行≤列、左下の人は列≤行の三角領域に限られる。対角の得点を別に一度だけ加えれば、残り2経路は独立に時刻と横ずれのDPで最大化できる。

## 計算量・制約

時間 $O(N^2)$、領域 $O(N)$。
