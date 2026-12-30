---
title: 左・右・下方向の到達閉包の削除による残存重み和最大化
documentation_of: ../../daily/algorithm/DownwardCascadeSelection.hpp
---

正負の印と壁がある盤で、一点を選ぶとそこから壁を通らず左・右・下だけで行ける全マスが壁になる。繰り返した後に残る正負の印の合計の最大値を求める。

## API

`downward_cascade_selection(board)`。+ が1、- が−1、# は壁。返す二値盤では残した印が1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DownwardCascadeSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits board(2, std::string(1, '-'));
    board[0][0] = '+';
    const auto result = downward_cascade_selection(board);
    assert(result.first == 1 && result.second.size() == 2);
    assert(result.second[0] == "1" && result.second[1] == "0");
}
~~~
{% endraw %}

## 正当性

消えた集合は初期の有向到達関係で下流に閉じる。既に消えたマスで新しい探索が止まっても、その下流は既に消えているからである。逆に任意の下流閉集合はその各点を順に消せば実現できる。残す集合は前提（上流）を全て含む閉集合なので最大重み閉包を最小カットに帰着する。

## 計算量・制約

$S=HW$ として時間 $O(S^3)$、空間 $O(S)$（Dinic 法の一般保証）。
