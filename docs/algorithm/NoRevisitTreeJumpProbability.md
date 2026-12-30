---
title: 未訪問隣接頂点への一様移動の指定時刻確率（木）
documentation_of: ../../daily/algorithm/NoRevisitTreeJumpProbability.hpp
---

## 問題

木の根から毎秒、未訪問の隣接点を等確率で一つ選ぶ。行き止まりなら停止するとき、時刻 T に指定点にいる確率を求める。

## API

`no_revisit_tree_jump_probability(parent, target, t)` は `{positive, denominator_factors}`。正なら分子は 1、分母は正の整数の積。`approximate()` が `long double` 近似を返す（極小値は 0 に丸め得る）。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

訪問済みの親へは戻れないので、根から目的点へ至る唯一の道を選び続ける必要がある。各辺を選ぶ確率は親の子数の逆数。到着前、または子を持つ点に到着した後の時刻ではその点にいない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoRevisitTreeJumpProbability.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=no_revisit_tree_jump_probability({-1,0,0,1},3,8);
    assert(z.positive && z.approximate()==0.5L);
}
~~~
{% endraw %}
