---
title: 隅でも接しないL型トロミノに印を分解する
documentation_of: ../../daily/algorithm/SeparatedLTrominoes.hpp
---

マス目の印をすべて、3マスのL字型タイルでちょうど覆う。異なるタイルが辺または頂点を共有してはならないとき、可能なら全タイルの3座標を返す。

## API

`separated_l_trominoes(g)`。印は1、背景は0。空の印集合は0枚で可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SeparatedLTrominoes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=separated_l_trominoes({"10","11"});
    assert(a&&a->size()==1);
}
~~~
{% endraw %}

## 正当性

別のタイル間に8近傍の接触がないため、個々のタイルは印の8連結成分そのもの。各成分がちょうど3セルで、外接箱が2行2列なら必ずL字である。

## 計算量・制約

時間・領域 $O(HW)$。幅0では行検査 $O(H)$。
