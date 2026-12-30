---
title: 互いに重ならない水平区間の垂直移動後の停止座標
documentation_of: ../../daily/algorithm/FallingHorizontalBars.hpp
---

長方形の盤に重ならない横棒を置き、他の棒や床に支えられるまで全てを下へ落とす。すべてが停止したときの各棒の行番号を求める。

## API

`falling_horizontal_bars(h,w,bars)`。各 `HorizontalBar{row,left,right}` は列の半開区間で、行は上から数える。初期に重なる棒は拒否。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingHorizontalBars.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=falling_horizontal_bars(8,10,{{0,0,4},{5,2,3},{2,5,7}});
    assert((r==std::vector<int>{6,7,7}));
}
~~~
{% endraw %}

## 正当性

下の棒は上の棒に押し下げられない。初期に下にあるものから確定すれば、現在の範囲を支える障害物の最上行の一つ上が停止行である。全ての棒端で座標圧縮し、区間最小値・区間代入を行う。

## 計算量・制約

棒数 $B$ に対し時間 $O(B\log B)$、追加領域 $O(B)$。盤の面積を確保しない。
