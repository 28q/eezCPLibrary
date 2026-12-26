---
title: 三目並べが引分なら獲得マスの合計で勝者を決める
documentation_of: ../../daily/algorithm/ScoredThreeInRow.hpp
---

重みが書かれた空の3×3盤に先後が交互に石を置く。先に縦・横・斜めに3石をそろえると即勝利。それが起きず全マスが埋まると、重みの合計が高い側が勝つ。最善プレイ時の勝者と最善の初手を求める。

## API

`scored_three_in_row(weights)`。長さ9の32ビット整数配列で行優先。返値 outcome は先手勝+1/後手勝−1/引分0、first は0始まり座標列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScoredThreeInRow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<std::int32_t,9> a{};auto r=scored_three_in_row(a);
    assert(r.outcome==0&&r.first.size()==9);
}
~~~
{% endraw %}

## 正当性

盤面を各マス0・1・2の三進数で表す。三目が生じたら残りの得点によらず終了し、満杯なら点差の符号を返す。それ以外では先手は最大値、後手は最小値を取るため、埋まったマスが多い状態からの帰納法で正しい。

## 計算量・制約

9マス固定。時間 $O(9\cdot3^9)$、領域 $O(3^9)$。
