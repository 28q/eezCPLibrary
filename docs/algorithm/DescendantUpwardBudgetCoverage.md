---
title: 子孫それぞれの上り予算内にある祖先の担当件数
documentation_of: ../../daily/algorithm/DescendantUpwardBudgetCoverage.hpp
---

## 問題

距離付き根付き木の各駅から、予算の限り上り道をたどる。各駅を厳密な祖先として通れる出発駅の数を求める。

## API

`descendant_upward_budget_coverage(parent, length, budget)`。`length[v]` は親への非負辺長（根は無視）、`budget[v]` はその駅固有の上り距離上限。距離上限 0、辺長 0 にも対応。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

巡回中の根から現在駅までの距離列は非減少。二分探索すれば、届く最上段が分かる。寄与する区間は親からその最上段までなので、親に +1、その最上段の親に -1 を置き、子から親に累積する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DescendantUpwardBudgetCoverage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((descendant_upward_budget_coverage({-1,0,1},{0,2,3},{0,1,5})==std::vector<int>{1,1,0}));
}
~~~
{% endraw %}
