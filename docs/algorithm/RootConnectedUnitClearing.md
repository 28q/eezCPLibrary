---
title: 根を含む連結頂点集合の単位加減算による全零化
documentation_of: ../../daily/algorithm/RootConnectedUnitClearing.hpp
---

## 問題

整数列を頂点に持つ根付き木に対し、根を含む連結頂点集合の値を一斉に 1 加減する。全値を 0 にする最少回数を求める。

## API

`root_connected_unit_clearing(parent, values)` は `{increments, decrements}`。`moves()` が総手数。頂点値は `int32_t`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

各子に必要な増加手数の最大と減少手数の最大は親の下限。同じ符号の手順を枝ごとに並べ替え、同時に処理する枝の領域を親頂点でつなげば最大回数で並行できる。親頂点に残る値だけ反対符号の操作を親単独へ足すことが必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootConnectedUnitClearing.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=root_connected_unit_clearing({-1,0,0},{0,1,-1});
    assert(z.increments==1 && z.decrements==1 && z.moves()==2);
}
~~~
{% endraw %}
