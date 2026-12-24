---
title: 五目並べの盤面が合法な着手列から到達可能か
documentation_of: ../../daily/algorithm/GomokuLastPlacement.hpp
---

空の盤から交互に一石ずつ置き、先に縦横斜めに $K$ 個以上連ねた時点で終了する。与えられた盤に至る合法な履歴を求める。

## API

`gomoku_last_placement(board,run=5)`（名前空間 `eez::daily::board`）

黒 `o` が先手、白 `x` が後手、空きは `.`。`nullopt` は不可能。自由な着手で、重力や禁手はない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GomokuLastPlacement.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=gomoku_last_placement({"ooo","xx."},3); assert(r && r->moves.size()==5);
}
~~~
{% endraw %}

## 判定の根拠

個数から最終手の色が定まる。相手に勝ち筋があれば不可能。勝ち筋の各極大な連に含まれる全長 $K$ 窓を同時に壊せる一石を探す。この石を除いた盤は勝ち筋なしなので、残りはどんな交互順でも途中勝利はない。

## 計算量と契約

時間・領域 $O(HW)$。四方向の各極大連と、その中央の候補を一度ずつ走査する。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
