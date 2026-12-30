---
title: 行・列に対する chmin 操作で目標行列を構成
documentation_of: ../../daily/algorithm/LineHeightMowing.hpp
---

全マス同じ初期高さの芝生に対し、行または列を選んで設定値より高い部分だけを刈る。目標高さを実現できるかと、可能な場合の刈高を求める。

## API

`line_height_mowing(target,initial)`。目標高度は初期値以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LineHeightMowing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!line_height_mowing({{2,2},{2,1}},3)); assert(line_height_mowing({{2,2},{1,1}},2));
}
~~~
{% endraw %}

## 正当性

各行の刈高はその行の目標最大値以上、各列も同様。それぞれを許される最小の値に設定した結果は両者の小さい方。これでも目標より高いセルを下げると、同じ行か列の別の目標を壊す。

## 計算量・制約

時間 $O(HW)$、空間 $O(H+W)$。
