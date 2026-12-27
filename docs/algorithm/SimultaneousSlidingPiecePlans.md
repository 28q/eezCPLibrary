---
title: チェス駒が同じ秒に同じマスを踏まない同時移動計画を数える
documentation_of: ../../daily/algorithm/SimultaneousSlidingPiecePlans.hpp
---

8×8盤の相異なる開始マスにルーク・ビショップ・クイーンを高々4個置く。各駒は1方向の任意の到達マスを選び、毎秒1マス進んで以後留まる。同じ整数時刻に同じマスにいない選び方を数える。

## API

`simultaneous_sliding_piece_plans(pieces,starts)`。駒は rook, bishop, queen、0始まり。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousSlidingPiecePlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto n=simultaneous_sliding_piece_plans({"rook"},{{0,0}}); assert(n==15);
}
~~~
{% endraw %}

## 正当性

各駒の一意な行先ごとに0〜7秒の位置を列挙する。それ以降は全員停止しているため、組合せ追加時に各既決駒との8時刻を照合すれば全衝突をちょうど検出できる。

## 計算量・制約

駒数 $P\le4$、候補数上限28。時間 $O(8P\cdot28^P)$、補助空間 $O(8\cdot28P)$。
