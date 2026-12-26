---
title: 既設道路を維持して指定次数の道路木を完成する
documentation_of: ../../daily/algorithm/ForestDegreeRoadCompletion.hpp
---

## 問題

既設辺を残し、各街の目標次数を満たして全体を一つの木にする追加辺列。

## API

`complete_road_forest(degree,roads)`。次数は非負、頂点は 0 始まり。`nullopt` は不可能、空の辺列は既に完成を表す。1 頂点なら次数は 0。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

固定辺が森であることを調べ、各頂点の残り次数を対応する成分の端点リストに集める。成分が $C>1$ 個のとき、各リストは非空で全長は $2(C-1)$ でなければならない。長さ 1 の成分を長さ 2 以上の成分に接続して取り除くと同じ条件が保たれる。最後の二成分を結べばすべての端点をちょうど消費する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForestDegreeRoadCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>d{1,2,1};std::vector<std::pair<int,int>> e{{0,1}};
    auto x=complete_road_forest(d,e);assert(x && x->size()==1);
}
~~~
{% endraw %}
