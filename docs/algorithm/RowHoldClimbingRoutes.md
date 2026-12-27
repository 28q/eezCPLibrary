---
title: 各段で横移動を高々一度使う登攀経路を数える
documentation_of: ../../daily/algorithm/RowHoldClimbingRoutes.hpp
---

足場 . と空所 # の長方形盤を最下段から最上段へ登る。一歩は距離D以内で一段上または同段の別の足場に移り、各段で同段移動を高々一度行う。足場を通る順序の総数を求める。

## API

`row_hold_climbing_routes(board,d,mod=1000000007)`。上が0行。Dは正整数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowHoldClimbingRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(row_hold_climbing_routes({"..","#."},1)==2);
}
~~~
{% endraw %}

## 正当性

各段で最初に着く列の通り数を、横差D以内で区間和して最後の足場別の通り数を得る。同じ列を選ぶ項は横移動なしに対応する。高さ1の段間移動では整数の横差は最大D−1なので、次段には半径D−1の区間和を渡す。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(W)$。
