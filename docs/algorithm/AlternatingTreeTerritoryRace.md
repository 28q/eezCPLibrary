---
title: 木上で隣接未選択点を交互に取る二者の占有数と勝敗
documentation_of: ../../daily/algorithm/AlternatingTreeTerritoryRace.hpp
---

## 問題

木の異なる二地点から交互に、自分の領地に隣接する未占領地を 1 頂点取る。手がなくなると負けるとき先手の必勝可否を求める。

## API

`alternating_tree_territory_race(parent, first, second)` は `{first_size, second_size}`。異なる初期頂点を指定し、`first_wins()` が勝敗を返す。同数なら先手の手が先に尽きる。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

両者を結ぶ唯一の道を先に伸ばす戦略では、先手は中点まで（等距離なら先手）、後手はその次まで確保できる。境界の辺を超えて奪うには相手の確保済み頂点を通る必要がある。他の枝は連結な自分側だけから回収できるので、相手が逸れてもこの領地数を保証できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingTreeTerritoryRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=alternating_tree_territory_race({-1,0,1},0,2);
    assert(s.first_size==2 && s.first_wins());
}
~~~
{% endraw %}
