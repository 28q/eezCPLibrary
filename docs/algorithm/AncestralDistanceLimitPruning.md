---
title: 祖先からの距離上限を破る頂点をなくす最少の葉撤去
documentation_of: ../../daily/algorithm/AncestralDistanceLimitPruning.hpp
---

## 問題

負の辺長もある根付き木で、各頂点までの任意の祖先からの経路和がその頂点の上限以下となるよう、最少数の葉を順に消す。

## API

`ancestral_distance_limit_pruning(parent, edge_to_parent, limit)`。辺長は符号付き 32 bit、頂点上限は非負の `uint32_t`。根に対応する辺長だけは無視する。返す頂点を順に消すと、それぞれ削除時点で葉。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

頂点 $v$ で終わる祖先からの経路和の最大を $f(v)$ とすると $f(v)=\max(0,f(p)+w_{pv})$。これが上限を超えた頂点 $v$ を残すには祖先も残す必要があり、違反を避けられない。したがって $v$ と子孫はすべて撤去必須。違反頂点の部分木の和集合を葉側から消せばすべての上限を守れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AncestralDistanceLimitPruning.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((ancestral_distance_limit_pruning({-1,0,1},{0,7,-8},{0,3,0})==std::vector<int>{2,1}));
}
~~~
{% endraw %}
