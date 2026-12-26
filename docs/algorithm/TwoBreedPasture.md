---
title: 同一ラベルまたはちょうど二種のラベルからなる最大連結領域
documentation_of: ../../daily/algorithm/TwoBreedPasture.hpp
---

ラベル付き格子盤で、1種類だけのセルからなる最大の4連結領域と、ちょうど2種類を両方含む最大の4連結領域を求める。

## API

`two_breed_pasture(a)`。色は任意の32bit整数。二色の候補がないとき、単色答えを二色答えに流用しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoBreedPasture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=two_breed_pasture({{1,1,2},{3,2,2}});
    assert(v.one==3 && v.two==5);
}
~~~
{% endraw %}

## 正当性

まず同色成分を1頂点に縮約し面積を重みにする。境界を両側のラベルの無順序対で分類すると、ある二色で使える全辺が一つのグループにそろう。そのグループ内だけを連結して成分重みを最大化する。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、領域 $O(S)$。
