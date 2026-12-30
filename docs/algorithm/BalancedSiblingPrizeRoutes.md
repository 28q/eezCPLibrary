---
title: 兄弟への通過本数差が1以下の K 根パスの最大重み和
documentation_of: ../../daily/algorithm/BalancedSiblingPrizeRoutes.hpp
---

## 問題

根から出る K 本の旅程を選び、兄弟駅の通行本数差を 1 以下に保つ。各駅の非負得点と通行本数との積の総和の最大値を求める。

## API

`balanced_sibling_prize_routes(parent,score,k)`。`score` と本数 $k$ は非負 32 bit。総得点が 64 bit を超える場合は `overflow_error`。途中終了も可だが非負得点なので葉まで伸ばしてよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

ある駅に $q$ 本来れば各子に床または天井本数を渡す。床本数の最適値に、余りの本数だけ「もう一本増やしたときの利得」が大きい子から加える。$q+1$ 本なら次に大きい利得を追加する。この二値を葉側から計算すれば、$K$ 本の経路を展開しなくてよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BalancedSiblingPrizeRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(balanced_sibling_prize_routes({-1,0,0},{2,7,4},3)==24);
}
~~~
{% endraw %}
