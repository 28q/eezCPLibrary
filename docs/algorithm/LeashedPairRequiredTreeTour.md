---
title: 二点間距離を常に D 以下に制限した木の指定点訪問の最少総移動
documentation_of: ../../daily/algorithm/LeashedPairRequiredTreeTour.hpp
---

## 問題

根の二駒を一歩ずつ別々に動かす。駒ごとの要訪問駅リストを満たし、二駒の距離を常に D 以下に保って根へ戻る最少総手数を求める。

## API

`leashed_pair_required_tree_tour(parent,first,second,d)`。両駒は根発着。駅は好きな順に訪れ、要訪問駅の重複を許す。隣接一歩を一駒のみ動かして 1 手。

## 計算量

時間 $O(N+A+B)$、空間 $O(N)$。$A,B$ は要訪問駅数。

## なぜ正しいか

一方が要駅にいる時、他方もその駅から $D$ 段上の祖先の部分木へ入っていなければならない。この祖先を他方の必訪集合に足し、それぞれ根への経路で閉じる。各必要辺は往復 2 手が下界。共通辺では二駒が続けて進み、一駒だけ必要な枝は相方が分岐駅で待つ。片側だけの枝は深さが最大 $D$ であり、下界と同じ手数で巡れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeashedPairRequiredTreeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto ans=leashed_pair_required_tree_tour({-1,0,1,2},{3},{},1);
    assert(ans && *ans==10);
}
~~~
{% endraw %}
