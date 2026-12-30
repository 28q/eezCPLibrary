---
title: 頂点ごとの全隣接辺処理順序制約付き最短日数
documentation_of: ../../daily/algorithm/OrderedLeagueMatchDays.hpp
---

## 問題

各選手に対戦相手の全順序が指定される。一人一日一試合までで全試合を行う最少の日数と各日の組合せを求める。

## API

`ordered_league_match_days(order)` を呼ぶ。各選手の行は自分以外の全選手の順列。日別の 0 始まりの選手番号ペアを返し、日数は戻り値の長さ。0 人・1 人なら 0 日。

## 計算量

$N$ 選手について時間・空間 $O(N^2)$（返す全対戦を含む）。

## なぜ正しいか

両選手が互いを次の対戦相手として待つ試合だけが、その日に実行可能である。実行可能な試合同士は選手を共有しないので全て同日に行える。任意の可能な日程でも、これらの試合を今日に前倒しして他の試合を妨げることはない。日ごとにこの貪欲選択を繰り返し、更新した選手の次の対戦だけを確認する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedLeagueMatchDays.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=ordered_league_match_days({{1,2},{0,2},{0,1}});
    assert(d && d->size()==3);
}
~~~
{% endraw %}
