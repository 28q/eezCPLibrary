---
title: 偶数距離の子孫の一括反転による二値頂点列変換
documentation_of: ../../daily/algorithm/AlternatingDepthSubtreeFlips.hpp
---

## 問題

各頂点に 0/1 を持つ根付き木に対し、一頂点を選び偶数距離の子孫（自分を含む）を一斉反転する。目標列への最短操作列を求める。

## API

`alternating_depth_subtree_flips(parent, initial, target)`。値は両配列とも 0/1。空列は一致済み。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

各操作は自己逆で互いに可換。同じ頂点を二度選ぶ必要はない。根から順に頂点を確定すると、それを変え得る未確定操作は自身のものだけなので選択は一意に強制され、最短になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingDepthSubtreeFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=alternating_depth_subtree_flips({-1,0,1},{0,0,0},{1,0,1});
    assert((a==std::vector<int>{0}));
}
~~~
{% endraw %}
