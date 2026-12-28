---
title: 直交二駒の指示手を違反・継続・手詰まりに分類する
documentation_of: ../../daily/algorithm/OrthogonalRoyalMoveAudit.hpp
---

一歩の直交駒Kと飛車型の駒Qがあり、相手が到達可能なマスには動けない。Qの指示手に対し、状態違反・移動違反・相手隣接・継続・手詰まりを区別する。

## API

`orthogonal_royal_move_audit(h,w,k,q,to)`。QはKを飛び越せない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthogonalRoyalMoveAudit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(orthogonal_royal_move_audit(8,8,{0,0},{1,7},{1,1}).status==RoyalMoveStatus::stop);
}
~~~
{% endraw %}

## 正当性

Qの非零移動線分にKが含まれる指示を除外し、Kが次に動ける四候補から盤外とQの射線上を取り除く。

## 計算量・制約

時間・空間 $O(1)$。
