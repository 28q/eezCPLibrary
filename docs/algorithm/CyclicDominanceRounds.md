---
title: K 値の循環優越関係による四近傍同時置換の反復
documentation_of: ../../daily/algorithm/CyclicDominanceRounds.hpp
---

K 種類のセル値を持つ格子で、値 $i$ は四近傍の値 $(i+1)\bmod K$ を置換する。全セルの判定は更新前の盤面を使う。指定回数適用した盤面を求める。

## API

`cyclic_dominance_rounds(board,k,rounds)`。ゼロ回、または更新が無い状態で直ちに終了。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicDominanceRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix m(1,std::vector<int>{0,1,2}); auto z=cyclic_dominance_rounds(m,3,1); assert(z.board[0][1]==0 && z.board[0][2]==1);
}
~~~
{% endraw %}

## 正当性

各色を上書きできるのは唯一の直前色のみ。更新前の四隣にその色があるかを見て別の配列に書けば競合する同時更新も一意に決まる。

## 計算量・制約

$T$ ラウンドに対して時間 $O((T+1)HW)$、空間 $O(HW)$。
