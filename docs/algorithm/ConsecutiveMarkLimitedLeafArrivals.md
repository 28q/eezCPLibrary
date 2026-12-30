---
title: 根からのパス上の連続指定ラベル数上限を満たす葉数
documentation_of: ../../daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp
---

## 問題

根からどの葉へ向かうかを選ぶ。途中で指定された種類の駅が上限を超えて連続しない旅程の行先を求める。

## API

`consecutive_mark_limited_leaf_arrivals(parent,marked,limit)`。`marked` は 0/1。根と到着駅も連続長に含める。上限が 0 なら無印だけを通る。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

親から引き継ぐのは、そこまでに上限違反があったかと、最後に連続している指定駅数だけ。無印なら連続長を 0 にし、違反があった枝は子に進まない。これで道全体が条件を満たす葉だけが残る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConsecutiveMarkLimitedLeafArrivals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((consecutive_mark_limited_leaf_arrivals({-1,0,0,1},{1,1,0,0},1)==std::vector<int>{2}));
}
~~~
{% endraw %}
