---
title: 単調路がちょうど指定本数になる障害物盤を構成する
documentation_of: ../../daily/algorithm/FewMonotonePathCanvas.hpp
---

H×W盤の左上から右下へ右または下に進む経路がちょうどK本になるように障害物を配置する。ここで0≤K≤4。

## API

`few_monotone_path_canvas(h,w,k)`。出口への必須通路を延長するため盤面サイズは任意。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FewMonotonePathCanvas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=few_monotone_path_canvas(3,3,4); assert(b && (*b)[0][2]=='#' && (*b)[2][0]=='#');
}
~~~
{% endraw %}

## 正当性

K=1は1本の通路。K≥2では2×Kの全開矩形がちょうどK本を生み、転置も可能。K=4で長辺も3の場合に残る3×3では右上と左下だけを塞ぐと4本になる。それ以外の不足寸法は一行か2×B(B<K)で、全開でも本数が不足する。余白にはゴールに至る一本道だけを開ける。

## 計算量・制約

時間・空間ともに $O(HW)$。
