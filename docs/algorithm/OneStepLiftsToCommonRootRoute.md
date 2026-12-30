---
title: 各頂点を親へ高々一回移しすべてを根からの一パスに載せる判定
documentation_of: ../../daily/algorithm/OneStepLiftsToCommonRootRoute.hpp
---

## 問題

根付き木の駅リストを受け取り、各駅をその場または親に移して全駅を一本の根からの単純路に載せられるか判定する。

## API

`OneStepLiftsToCommonRootRoute(parent).endpoint(stations)`。戻り値は `optional<int>`。経路は根から返された終点まで、空リストには根を返す。

## 計算量

構築は時間・空間 $O(N)$。リスト長 $S$ ごとの照会は時間 $O(S+1)$、追加空間 $O(1)$。

## なぜ正しいか

全ての駅を、それぞれ親（根なら根）へ最大限一段上げて考えてよい。ある解で駅を動かさなかったとしても、その経路には親も載るからである。得られた駅が最深の一駅の祖先かを全件確かめれば、一本の経路に載るかの必要十分条件になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneStepLiftsToCommonRootRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    OneStepLiftsToCommonRootRoute idx({-1,0,0,1,2});
    assert(!idx.endpoint({3,4}) && idx.endpoint({1,3}));
}
~~~
{% endraw %}
