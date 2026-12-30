---
title: 機能グラフに一度だけ追加辺の利用を許す到達終端集合
documentation_of: ../../daily/algorithm/OneUnforcedMoveTerminals.hpp
---

## 問題

各地点で通常は決まった次の駅へ進み、指定がなければ止まる。一度だけ別の有向辺を使ってよいとき、停止し得る全駅を求める。

## API

`possible(next,extra,s)`。`next[v]=-1` は通常停止、その他は強制遷移先。`extra` は一度だけ許される辺の一覧。停止駅でも予定外の辺を使える。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

通常遷移は使用有無を変えず、予定外の辺は未使用から使用済みへ進む。二層の到達性を探索し、どちらかの層で着ける通常終端だけが停止候補になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneUnforcedMoveTerminals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((OneUnforcedMoveTerminals::possible({1,0,-1},{{1,2}},0)==std::vector<int>{2}));
}
~~~
{% endraw %}
