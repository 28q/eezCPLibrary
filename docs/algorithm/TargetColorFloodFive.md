---
title: 左上の連結成分を五回塗り替え指定色になる最大面積を求める
documentation_of: ../../daily/algorithm/TargetColorFloodFive.hpp
---

六色の格子で、左上の同色四連結領域を任意の色に置き換える。同色に接すれば結合する。五手後に指定色の領域をどこまで広げられるかを求める。

## API

`target_color_flood_five(a,target)`。最大8×8、色1..6。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TargetColorFloodFive.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{1,2,3});assert(target_color_flood_five(a,3).cells==3);
}
~~~
{% endraw %}

## 正当性

領域の外の色は不変で、領域は減らない。次の色により連結する外部セルを加える。最初の四手は全列挙し最後を目標色に固定すれば十分。

## 計算量・制約

セル数 $V\le64$。時間 $O(6^4V)$、空間 $O(V)$。
