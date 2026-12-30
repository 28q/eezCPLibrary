---
title: 頂点重みを子孫葉に配分する最大葉重みの最小化
documentation_of: ../../daily/algorithm/DownstreamLeafLoadCap.hpp
---

## 問題

根付き木の各地点に人数があり、全員をそれぞれ子孫の葉へ送る。葉に集まる人数の最大値を最小化する。

## API

`downstream_leaf_load_cap(parent, people)`。人数は頂点ごとの `uint32_t`。一人ずつ異なる行先を選べる。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

部分木内の全員はその内部の葉にしか行けず、総人数を葉数で割った切り上げ以上の容量が必要。全部分木でこの条件を満たせば、下から子の住民を先に割り当て、親の住民は残った葉容量に自由に詰められる。よって全部分木の下限の最大値が必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DownstreamLeafLoadCap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(downstream_leaf_load_cap({-1,0,0},{3,0,5})==5);
}
~~~
{% endraw %}
