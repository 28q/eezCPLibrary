---
title: 道路を一本だけ外して二部に分けられる全候補
documentation_of: ../../daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
---

## 問題

無向道路を一本だけ除去し、残る各道路の両端が別の組になるよう全駅を二組に分類できるか。除去可能な道路 ID を全て列挙する。

## API

`SingleRoadRemovalsForTwoZones::solve(n, edges)`。0 始まり。非連結、多重辺、自己辺可。元が二部なら入力の全道路を返す。空列も正当な出力。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

全域森を深さの偶奇で塗る。矛盾する非木辺の総数を $B$ とする。非木辺を除いて直るのはそれが唯一の矛盾のとき。木辺の場合は切り口の片側の色を反転するしかないので、矛盾 $B$ 本全てが切り口を横切り、元々整合していた非木辺が一本も横切らないことが必要十分。各非木辺の木上経路への加算を端点と LCA の差分でまとめる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRoadRemovalsForTwoZones.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,0},{2,3}};
    assert((SingleRoadRemovalsForTwoZones::solve(4,e)==std::vector<int>{0,1,2}));
}
~~~
{% endraw %}
