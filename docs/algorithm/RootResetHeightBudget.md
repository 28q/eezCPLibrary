---
title: 親を根に変更する回数制限付き木の高さ最小化
documentation_of: ../../daily/algorithm/RootResetHeightBudget.hpp
---

## 問題

根付き木で高々 K 個の辺の親側を根に付け替える。可能な最小高さと、その操作を行う頂点を求める。

## API

`root_reset_height_budget(parent, k)` は `{height, reset}`。高さは根から最深頂点までの辺数、`k>=0`。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

高さ上限 $H$ を固定。子から残った最深頂点との距離が $H-1$ に達する非根直下の頂点では、その部分木内に少なくとも一回の付け替えが要る。そこで現頂点を根直下にすると全子孫を救え、同じ枝のより下での付け替え以上に有利。最深側から確定した最少手数を用い、達成可能な最小高さを二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootResetHeightBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=root_reset_height_budget({-1,0,1,2,3},1);
    assert(r.height==2 && r.reset.size()==1);
}
~~~
{% endraw %}
