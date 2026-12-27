---
title: 配達済みの家が通行を塞ぐ直進巡回の順序数を求める
documentation_of: ../../daily/algorithm/SmokeBlockedDeliveryTours.hpp
---

教会から同じ行か列へ直進して未配達の家に降りる。未配達の家や教会は飛び越せるが、配達済みの家は飛び越せない。全ての家を一度ずつ訪問して教会に戻る順序を数える。

## API

`smoke_blocked_delivery_tours(board,max_states=3000000)`。.は空き、Hは家、Cは教会、家は23以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SmokeBlockedDeliveryTours.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(smoke_blocked_delivery_tours({"CH"})==1);
}
~~~
{% endraw %}

## 正当性

各建物の組について共通の行・列で間にある家をマスクにする。現在地と訪問集合が同じなら合法な残りの訪問順序は同じ。未訪問の行き先を選び、教会への最後の直進も同条件で確認する。

## 計算量・制約

家数 $P$、到達メモ状態数 $T$ として期待時間 $O(HW+P^3+TP)$、空間 $O(P^2+T)$。最悪は指数的。uint64の加算超過は例外。
