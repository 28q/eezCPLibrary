---
title: 先頭の一様確率削除・末尾移動で最後に残る初期位置の確率
documentation_of: ../../daily/algorithm/FairFrontRequeueSurvival.hpp
---

## 問題

列の先頭だけが等確率で脱落または末尾へ戻る。最終的に一人になるまで繰り返すとき、初期位置ごとの生存確率を求める。

## API

`fair_front_requeue_survival(n)`。$N\ge1$。更新時に $2^m-1\equiv0$ となり割れない場合は `domain_error`。

## 計算量

法を固定して時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

人数 $m$ での位置 $i$ の確率を $p_i$、一人減った列での確率を $q_i$ とする。$p_0=p_{m-1}/2$、$i>0$ では $p_i=(q_{i-1}+p_{i-1})/2$。これを一周代入すると $(2^m-1)p_0=\sum_{j=0}^{m-2}2^j q_j$。先頭を解き、残りを順に得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FairFrontRequeueSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=fair_front_requeue_survival(2);
    assert(p[0]==332748118 && p[1]==665496236);
}
~~~
{% endraw %}
