---
title: 根付き森の親への加算を伴う一度限りの頂点処理順最大化
documentation_of: ../../daily/algorithm/OneTimeParentCreditOrder.hpp
---

## 問題

根付き森で全駅を一度ずつ処理する。処理時の残高を得点にし、その額を親の残高に足す。最大得点と達成順を求める。

## API

`one_time_parent_credit_order(parent,balance)`。`parent[v] == -1` は根。それ以外の親は有効で森をなす。残高は符号付き 32 bit。途中・最終の得点合計が 64 bit に収まらない場合は `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

子から親への加算は、親より先に子を処理したときだけ親の得点に影響する。子で得られる余剰が非負なら先に処理して親に渡し、負なら親の後に回せば損しない。葉側からこの決定を行い、先行群の子から親への順と後行群の逆順を連結すれば全ての関係を満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneTimeParentCreditOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=one_time_parent_credit_order({-1,0,0},{2,3,-4});
    assert(z.first==4 && z.second.front()==1);
}
~~~
{% endraw %}
