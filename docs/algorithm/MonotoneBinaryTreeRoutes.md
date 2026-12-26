---
title: 0色の道のあとにだけ1色の道を使える頂点対を数える
documentation_of: ../../daily/algorithm/MonotoneBinaryTreeRoutes.hpp
---

## 問題

二色の辺を持つ木から、歩く辺色の列が0の並びに続く1の並びである異なる始終点の順序対を数える。

## API

`monotone_binary_tree_routes(parent, edge_to_parent)`。根の色の値だけは無視し、他の辺には 0 または 1 を指定。値は `uint64_t`。空木は 0。

## 計算量

時間 $O(N\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

色 0 だけの成分と色 1 だけの成分を別々に結ぶ。色が切り替わる頂点 $v$ を固定すると、両色を含む旅程の始点は $v$ と同じ 0 成分の他の頂点、終点は同じ 1 成分の他の頂点から独立に選べる。木なので選んだ二つの単色部分は $v$ 以外で交わらず、切替点も一意。単色の旅程は始点ごとに別に加算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneBinaryTreeRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(monotone_binary_tree_routes({-1,0,1},{0,0,1})==5);
}
~~~
{% endraw %}
