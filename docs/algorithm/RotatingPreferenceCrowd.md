---
title: 移動候補の優先順が毎回回る群集の衝突回避を模擬する
documentation_of: ../../daily/algorithm/RotatingPreferenceCrowd.hpp
---

無限格子に駒を置く。八近傍が空の駒は留まり、他は前方3セルが空く方向を北・南・西・東の巡回優先順で1つ選ぶ。同じ場所への複数提案はすべて取消し、次ラウンドへは優先方向を一つ繰る。

## API

`rotating_preference_crowd(starts,rounds)`。重複開始点は無効。空き数がuint64に入らない場合は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatingPreferenceCrowd.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=rotating_preference_crowd({{0,0},{0,1}},1); assert(r.points.count({-1,0}) && r.points.count({-1,1}));
}
~~~
{% endraw %}

## 正当性

更新前の盤で全提案を先に数える。行先の票数が1のときだけその駒を動かせば、処理順に依存せず複数提案の取消しが再現できる。

## 計算量・制約

駒数 $N$、ラウンド数 $T$ として初期化 $O(N\log N)$、各ラウンド $O(N\log N)$、空間 $O(N)$。
