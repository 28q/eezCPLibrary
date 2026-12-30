---
title: 辺色一種類だけの重みを変更した木距離クエリ
documentation_of: ../../daily/algorithm/HypotheticalSingleLineFarePaths.hpp
---

## 問題

色と長さ付きの木の道路について、一つの色の全道路長を仮に同じ値に替えたときの二駅間距離を照会ごとに求める。

## API

`HypotheticalSingleLineFarePaths::solve(parent, color, length, queries)`。`color[v],length[v]` は親辺の整数色と非負32 bit運賃（根は無視）。`Query{from,to,color,replacement}`。照会は互いに独立。

## 計算量

$Q$ 件で時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。

## なぜ正しいか

DFS 中の根から現在地までの総額と、各色の辺数・長さ合計を持つ。仮運賃なら旧色合計を引き、新単価と辺数の積を足せばよい。始終点とその LCA でこの根経路長を評価し、共通接頭辞の分を相殺する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HypotheticalSingleLineFarePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=HypotheticalSingleLineFarePaths;
    const std::vector<int> p{-1,0,1}, c{0,5,6};const std::vector<std::uint32_t> w{0,8,7};
    assert(R::solve(p,c,w,std::vector<R::Query>{{0,2,5,1}})[0]==8);
}
~~~
{% endraw %}
