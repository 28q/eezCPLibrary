---
title: 色番号順に直線上の品をすべて回収して戻る最短距離
documentation_of: ../../daily/algorithm/OrderedColorLineTour.hpp
---

## 問題

始点、終点、色付きの地点が与えられる。色が昇順になる順に全品を回収し終点まで進む最短距離。

## API

`ordered_color_line_tour(items,start,finish)`。`LineColorItem{coordinate,color}` は 32 ビット符号付き、同じ座標・色を許す。色を昇順に回収し、途中で他の色を通り過ぎてよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

同色をすべて回収するには、その色の最左・最右地点を両方訪れる必要十分がある。その一群の訪問を一方の端で終える最小費用だけを保持し、前の色の二状態から両端を貫く移動を加える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedColorLineTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<LineColorItem>a{{-1,1},{4,1},{2,2}};assert(ordered_color_line_tour(a,0,0)==10);
}
~~~
{% endraw %}
