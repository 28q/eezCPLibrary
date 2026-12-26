---
title: 指定した葉の訪問順でどの道路も往復一回だけ使う巡回路を作る
documentation_of: ../../daily/algorithm/PrescribedLeafInspectionTour.hpp
---

## 問題

根付き木と葉の順に対し、根に戻り全辺をちょうど二度通り、各葉を指定順に訪れる歩道を構成する。

## API

`prescribed_leaf_inspection_tour(parent, leaves)`。`leaves` は根付き木で子がない頂点の順列（単頂点の木では根だけ）。無効な葉一覧は `invalid_argument`、順序制約で旅程がないときは `nullopt`。

## 計算量

$N$ 頂点に対し時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

親辺を二回しか通れないので、一度入った子部分木のすべての葉はその部分木を出る前に処理する必要がある。従って各部分木の葉の通し番号は連続区間でなければならない。逆にこれが全頂点で成り立つなら、各親で最小葉番号順に子を巡る深さ優先の往復が指定順を満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedLeafInspectionTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=prescribed_leaf_inspection_tour({-1,0,0,1},{2,3});
    assert(r && *r==std::vector<int>({0,2,0,1,3,1,0}));
}
~~~
{% endraw %}
