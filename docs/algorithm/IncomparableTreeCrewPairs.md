---
title: 祖先関係にない頂点の最大非重複ペア数
documentation_of: ../../daily/algorithm/IncomparableTreeCrewPairs.hpp
---

## 問題

組織木から、どちらも他方の祖先でない二人を組にする。一人一組までのとき最大組数を求める。

## API

`incomparable_tree_crew_pairs(parent)`。木の祖先と子孫の関係は直接の親子に限らない。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

ある頂点は全子孫と組めない。子部分木の人数合計を $S$、最大の子の人数を $H$ とする。$H\le S/2$ なら異なる子どうしで $\lfloor S/2\rfloor$ 組作れる。そうでなければ重い子の内部最適組数 $D$ と、外の $S-H$ 人の合計が第二の上限。未使用の重い子の人を優先して外と組ませ、足りなければ内部の一組を分解すれば両上限の小さい方まで達せられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncomparableTreeCrewPairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(incomparable_tree_crew_pairs({-1,0,0,1,1})==2);
}
~~~
{% endraw %}
