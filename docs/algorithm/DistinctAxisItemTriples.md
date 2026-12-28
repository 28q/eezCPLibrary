---
title: 選んだ三品のうち、少なくとも片方の属性が全品で異なる選び方を数える
documentation_of: ../../daily/algorithm/DistinctAxisItemTriples.hpp
---

相異なる二属性の組 $(x_i,y_i)$ を持つ品から、相異なる添字を三つ選ぶ。 三つの第一属性が相異なるか、三つの第二属性が相異なる選び方を重複なしで数える。

## API

`distinct_axis_item_triples(items)`。入力の二属性組に重複がある場合は例外。$N\le10^6$。

~~~cpp
#include "daily/algorithm/DistinctAxisItemTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>a{ {1,1},{1,2},{2,1},{3,3} };assert(distinct_axis_item_triples(a)==3);
}
~~~

## 正当性と計算量

不適な三品では、第一属性の重複対と第二属性の重複対が異なり、一品だけを共有する。中心が $i$ のものは $(f_x-1)(f_y-1)$ 個。全三品からこの和を引く。

時間 $O(N\log N)$、空間 $O(N)$。
