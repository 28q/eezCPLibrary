---
title: 上下と左右の順序制約を満たすラベルの座標を作る
documentation_of: ../../daily/algorithm/DualAxisLabelPlacement.hpp
---

相異なる N ラベルを N 行 N 列に、一行一列につき一つずつ配置する。上下関係・左右関係として指定された厳密な先行制約をすべて満たす座標を求める。

## API

`dual_axis_label_placement(n,above,left)`。各対 `{a,b}` は a が b より上（左）。ラベルは $[0,N)$。空きセルを格納せずラベル順の座標を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DualAxisLabelPlacement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=dual_axis_label_placement(3,{{0,2}},{{2,0}});
    assert(p && (*p)[0].r<(*p)[2].r && (*p)[2].c<(*p)[0].c);
}
~~~
{% endraw %}

## 正当性

どちらかの軸に閉路があれば厳密な先行関係と矛盾する。両方が非巡回なら、各軸でトポロジカル順の位置を座標に選ぶと、重なりなくすべての制約を満たす。

## 計算量・制約

制約数合計 $M$ に対し時間・領域 $O(N+M)$。座標の行列展開は不要。
