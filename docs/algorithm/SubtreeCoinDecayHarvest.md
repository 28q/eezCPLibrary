---
title: 部分木への半減と固定費用の選択を伴う木DP
documentation_of: ../../daily/algorithm/SubtreeCoinDecayHarvest.hpp
---

## 問題

根付き木の各地点を親から順に回収する。費用を払って現価全額を得るか、その部分木の今後の価値を半減して半額を得るかを各地点で選んだときの最大収益を求める。

## API

`subtree_coin_decay_harvest(parent, coins, fee)` は `{points, halve}`。金額・手数料は非負の `uint32_t`、各半減は切り捨てる。

## 計算量

金額のビット数を $B=32$ として時間・空間ともに $O(NB)$。

## なぜ正しいか

ある頂点の現価に影響するのは、祖先で半減を選んだ回数だけ。同じ回数の子を続ける有料回収と、回数を 1 増やす半額回収の二通りを比較する。32 回半減すれば以後は全額 0 で、手数料を払わず処理できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubtreeCoinDecayHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto h=subtree_coin_decay_harvest({-1,0},{7,10},3);
    assert(h.points==11);
}
~~~
{% endraw %}
