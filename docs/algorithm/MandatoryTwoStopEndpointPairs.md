---
title: 二つの指定駅がどの行程にも含まれる起終点数
documentation_of: ../../daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
---

## 問題

連結な無向道路網と異なる指定駅 A,B に対し、他の二駅間の全ての道が A と B をともに経由するような順序なし駅対の個数を求める。

## API

`MandatoryTwoStopEndpointPairs::solve(n, roads, a, b)`。駅は 0 始まり。多重辺可。`left` と `right` の直積がちょうど答えで、`count()` は順序なし対の総数を返す。非連結や指定駅の重複は `invalid_argument`。

## 計算量

駅数 $N$、道路数 $M$ に対し、時間・空間とも $O(N+M)$。

## なぜ正しいか

A を除いたとき B から届かない駅を左、B を除いたとき A から届かない駅を右とする。左から右へは必ず A、B の順に通る。逆に A と B がともにある起終点の単純路を選ぶと、先に出会う指定駅を A として、始点から B を A なしで結ぶ道は存在しない（あれば終点まで A を避けられる）。終点についても同様。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MandatoryTwoStopEndpointPairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    assert(MandatoryTwoStopEndpointPairs::solve(4,e,1,2).count()==1);
}
~~~
{% endraw %}
