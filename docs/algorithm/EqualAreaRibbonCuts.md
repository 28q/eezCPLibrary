---
title: 二折れ線の間を等面積の縦切片に分ける
documentation_of: ../../daily/algorithm/EqualAreaRibbonCuts.hpp
---

同じx区間を覆う上下の区分線形グラフと個数Gを与える。間の領域を左からG等面積に分ける切断位置を求める。

## API

`equal_area_ribbon_cuts(lower,upper,g)`。両折れ線はx厳密増加で、交差不可・正面積。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualAreaRibbonCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=equal_area_ribbon_cuts({{0,0},{6,0}},{{0,3},{6,3}},3);assert(std::abs(z.cuts.back()-4)<1e-9L);
}
~~~
{% endraw %}

## 正当性

上下の折れ点を統合すると区間内の厚みは線形なので面積は台形積算。各目標を含む区間を順に見つけ、局所累積面積の単調二次式を二分探索で反転する。

## 計算量・制約

折れ点合計 $V$、二分回数 $I=80$ に対し時間 $O(V\log V+GI)$、空間 $O(V+G)$。
