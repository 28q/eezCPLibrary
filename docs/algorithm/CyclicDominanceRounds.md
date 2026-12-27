---
title: 循環する優先順位で隣のセルを同時に取り込む盤面を求める
documentation_of: ../../daily/algorithm/CyclicDominanceRounds.hpp
---

K色の格子で各ラウンドに色iが四近傍の色(i+1) mod Kを塗り替える。全セルの判定はラウンド開始時の盤面を使う。指定回数後の盤面を返す。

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
