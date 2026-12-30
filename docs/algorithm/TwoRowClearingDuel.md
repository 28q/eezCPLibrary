---
title: 二行格子の単調路消去ゲームの minimax 重み和
documentation_of: ../../daily/algorithm/TwoRowClearingDuel.hpp
---

非負得点の2行盤で、先手と後手が順に左上から右下まで右・下に歩く。先手は自分が通った得点を0にし、後手は通った残存得点を集める。先手が後手の最大得点を最小にする値と両者の最善経路を求める。

## API

`two_row_clearing_duel(g)`。2行、1列以上、得点は非負。二つの下移動列がそれぞれの経路を完全に定める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRowClearingDuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=two_row_clearing_duel({{2,5,4},{1,5,1}});
    assert(a.second_score==4&&a.first_down==1);
}
~~~
{% endraw %}

## 正当性

先手が列 c で折れると上段右側と下段左側だけが残る。後手は両方には行けないが、非負得点なので右端または左端で折れることによりいずれか一方を全て取れる。各 c の大きい側を比較して最小化する。

## 計算量・制約

時間 $O(W)$、追加領域 $O(1)$。
