---
title: 交互に右下へ動かす得点ゲームの最適な点差
documentation_of: ../../daily/algorithm/MonotoneSignedBoardGame.hpp
---

整数の得点がある格子の左上から2人が交互に右または下へ駒を1歩動かし、移動先の得点を自分に加える。両者が最適なときの先手得点−後手得点を求める。

## API

`monotone_signed_board_game(score)`。非空長方形の `Matrix`。左上自体の得点は加えない。終了は右下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneSignedBoardGame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monotone_signed_board_game({{1,-1},{1,-1}})==2);
}
~~~
{% endraw %}

## 正当性

手番プレイヤーから見た差では、移動して得る点から次の状態での相手の最適差を引く。終端の0から右と下を比較して大きい方を選ぶ後退DPで、最適な相手にも達成できる値が決まる。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。得点は符号付き32ビットで、経路上の合計は符号付き64ビットに収まる。
