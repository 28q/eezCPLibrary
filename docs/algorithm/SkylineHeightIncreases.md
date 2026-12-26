---
title: 各行・各列のスカイラインを保ったまま建物を最大限に高くする
documentation_of: ../../daily/algorithm/SkylineHeightIncreases.hpp
---

各セルの建物の高さを与える。任意のセルの高さを増やせるが、各行と各列の最大高度は変えてはいけない。増やせる総量の最大値と、それを実現する最終盤を求める。

## API

`skyline_height_increases(a)`。縦横正。高さは符号付き32ビット。変更には高さを減らす操作は含まない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SkylineHeightIncreases.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=skyline_height_increases({{3,0},{1,2}});
    assert(a.total_increase==3&&(a.board==Matrix{{3,2},{2,2}}));
}
~~~
{% endraw %}

## 正当性

各セルの高さは元の行最大と列最大のどちらも超えられない。両者の小さい方は元の高さ以上であるため、全セルを一斉にこの上限まで上げれば、元の極大値を失わず、成分ごとに最大である。

## 計算量・制約

時間 $O(HW)$、結果盤以外の領域 $O(H+W)$。
