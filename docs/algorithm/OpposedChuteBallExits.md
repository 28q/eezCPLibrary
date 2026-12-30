---
title: 各行の隣接方向一致で定まる列遷移の最終到達列
documentation_of: ../../daily/algorithm/OpposedChuteBallExits.hpp
---

すべてのセルに左または右へ傾いた斜板がある。上端の各列に球を入れる。斜板の向く側が壁、または隣の斜板とV字を作るなら球は詰まり、それ以外なら隣の列へ移って一段下に落ちる。各球の出口を求める。

## API

`opposed_chute_ball_exits(a)`。各値は−1（左）または+1（右）。行と列は正。固定盤を変更しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OpposedChuteBallExits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((opposed_chute_ball_exits({{1,1,-1,-1}})==std::vector<int>{1,-1,-1,2}));
}
~~~
{% endraw %}

## 正当性

最下行より下での出口は現在列自身。あるセルから隣列へ抜けられるなら、その一段下の出口を使う。抜けられなければ −1 として、下から上へ合成する。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。
