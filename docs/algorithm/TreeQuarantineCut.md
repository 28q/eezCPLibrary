---
title: 木の根と全指定頂点を分離する最小辺カット
documentation_of: ../../daily/algorithm/TreeQuarantineCut.hpp
---

## 問題

木の感染源集合と各辺の遮断費用から、全感染源と根を分離する最小費用と遮断辺集合を求める。

## API

`tree_quarantine_cut(parent,edge,infected)` は最小費用と遮断辺の子側頂点列、根自身が感染源なら `nullopt`を返す。

根の parent は−1、根の辺費用は使わない。親辺を切ると子孫全体が隔離される。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

ある枝では親辺を切るか、親辺を残して各子の感染源を個別に隔離するかの二択。感染頂点では辺を残せない。後順で最小を選び、上から枝を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeQuarantineCut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=tree_quarantine_cut(std::vector<int>{-1,0,1},std::vector<std::uint32_t>{0,2,5},std::vector<int>{0,0,1}); assert(a && a->cost==2);
}
~~~
{% endraw %}
