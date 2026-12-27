---
title: 隣のピンを飛び越えて消す最少残数
documentation_of: ../../daily/algorithm/OrthogonalPegSolitaire.hpp
---

穴・ピン・使用不能マスがある小盤で、ピンで隣のピンを飛び越えてその先の空き穴に入り、飛び越えたピンを消す。最少の残数とその手数を求める。

## API

`orthogonal_peg_solitaire(board)`。64マス以内・ピン12本以下、# は使用不能、. は空き穴、o はピン。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthogonalPegSolitaire.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [left,moves]=orthogonal_peg_solitaire({"oo."}); assert(left==1 && moves==1);
}
~~~
{% endraw %}

## 正当性

合法な三つ組ごとに2ピンと空穴の占有マスクを固定する。その三つ組の占有を反転して辿れる全状態を調べる。1手で必ず1本減るため最適な手数も初期本数との差で決まる。

## 計算量・制約

$S=HW$、訪問状態数を $V$ とすると、平均時間 $O(SV)$、空間 $O(S+V)$。探索は指数的になり得る。
