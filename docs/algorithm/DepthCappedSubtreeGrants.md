---
title: 指定された下り段数までの子孫に一括支給
documentation_of: ../../daily/algorithm/DepthCappedSubtreeGrants.hpp
---

## 問題

根付き木と複数の支給命令がある。命令元から指定段数以内の子孫に同額ずつ加算して、各駅の最終受取額を求める。

## API

`depth_capped_subtree_grants(parent, grants)`。`grant = (駅, 最大段数, 増減額)`。段数は非負、額は符号付き 32 bit。出発駅自身を含む。

## 計算量

時間・空間 $O(N+Q)$。

## なぜ正しいか

根から現在駅への経路上で有効な支給額を持つ。命令元で額を加え、効力の最後の深さの次で取り消す。ある子の走査後は差分を元に戻し、別の枝にその命令を流さない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DepthCappedSubtreeGrants.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=depth_capped_subtree_grants({-1,0,1,0},{{0,1,4},{1,1,-2}});
    assert((z==std::vector<std::int64_t>{4,2,-2,4}));
}
~~~
{% endraw %}
