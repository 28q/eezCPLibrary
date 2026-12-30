---
title: 指定頂点をちょうど一つ含む木の頂点対数
documentation_of: ../../daily/algorithm/TreePathsWithOneInspectionStop.hpp
---

## 問題

木と検査駅の印が与えられる。異なる二駅を結ぶ道が、両端を含め検査駅をただ一つ通る駅対の数を求める。

## API

`TreePathsWithOneInspectionStop::count(parent,marked)` は `uint64_t` を返す。根の親を `-1`、印を 0/1 で指定する。`marked[v]` は事前に自由に定義できる。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

各部分木で、根から下の端点までに通る印が 0 個・1 個の端点数を持つ。子を順に追加し、すでに統合した側と新しい子側の印の個数の和が 1 になる組を数える。各道はその最浅頂点でただ一度だけ数えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreePathsWithOneInspectionStop.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1},mark{0,1,0,0};
    assert(TreePathsWithOneInspectionStop::count(p,mark)==5);
}
~~~
{% endraw %}
