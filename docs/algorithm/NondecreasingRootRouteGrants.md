---
title: 根からの単調パス加算で各頂点値を指定区間に収める最少回数
documentation_of: ../../daily/algorithm/NondecreasingRootRouteGrants.hpp
---

## 問題

各駅の残高を 0 から始め、根から任意の駅までの各駅に下るほど小さくならない額を一度に加える。全残高を指定区間にする最少操作数を求める。

## API

`nondecreasing_root_route_grants(parent,low,high)`。$0\le low_v\le high_v$、境界は 32 bit 非負整数。`ends.size()` が最少操作数。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

子部分木で必要な回数だけ処理したとき、親に上げられる額は子の達成額の和までであり、0 からその値まで自由に小さくできる。この和が下限未満なら、部分木内で少なくとももう一回必要で、駅自身を終点にすれば上限まで達成できる。それ以外は回数を増やさず、親向けに使える額を上限で切って最大化する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NondecreasingRootRouteGrants.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=nondecreasing_root_route_grants({-1,0,0},{5,1,1},{5,2,2});
    assert(r.ends.size()==3 && r.balance[0]==5);
}
~~~
{% endraw %}
