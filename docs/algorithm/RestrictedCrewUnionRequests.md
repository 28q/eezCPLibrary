---
title: 禁止頂点対の同成分所属を避ける成分併合クエリ
documentation_of: ../../daily/algorithm/RestrictedCrewUnionRequests.hpp
---

## 問題

初めは一人ずつの班に対し、禁止ペアを同班にしない範囲で二人の班を合流させる。要求を順に受理したかを返す。

## API

`restricted_crew_union_requests(n, forbidden, requests)`。異なる人の無向禁止ペアを指定する。

## 計算量

禁止ペア数 $R$、要求数 $Q$ として時間 $O(N+(R\log N+Q)\log N)$、空間 $O(N+R+Q)$。

## なぜ正しいか

二班間に禁止ペアがあるかを代表元の隣接集合に持つ。合併できたら小人数の班を大きい班に吸収し、関係先の代表を付け替える。移動する禁止関係の端点は元の所属人数が倍以上になるため、各端点の付け替えは対数回。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestrictedCrewUnionRequests.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((restricted_crew_union_requests(3,{{0,1}},{{0,2},{2,1}})==std::vector<bool>{true,false}));
}
~~~
{% endraw %}
