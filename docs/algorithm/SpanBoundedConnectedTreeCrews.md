---
title: 頂点重みの最大値と最小値の差が D 以下の木の連結部分集合数
documentation_of: ../../daily/algorithm/SpanBoundedConnectedTreeCrews.hpp
---

## 問題

各頂点に標高のある木に対し、標高の最大値と最小値の差が D 以下となる空でない連結頂点集合の個数を求める。

## API

`span_bounded_connected_tree_crews(parent, height, d, mod)`。標高は `int32_t`、許容差・法は `uint32_t` (`mod>0`)。

## 計算量

時間 $O(N^2)$、補助空間 $O(N)$。

## なぜ正しいか

各集合を (標高, 番号) が最小の一意な頂点に帰属させる。そこから合法な頂点だけを辿ると、子側は選ばないか、子を含む連結集合を一つ選ぶかで独立。積を取って各最小頂点に足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SpanBoundedConnectedTreeCrews.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(span_bounded_connected_tree_crews({-1,0,1},{0,2,0},1,100)==3);
}
~~~
{% endraw %}
