---
title: 2×2 の四隅のうち三つを反転する
documentation_of: ../../daily/algorithm/ThreeCornerBoardFlips.hpp
---

二値盤面 $P,Q$ に対し、隣接する $2\times2$ 正方形の四セルのうち、異なる三セルを同時に反転して $P$ を $Q$ にする。

## API

`three_corner_board_flips(p,q)`（名前空間 `eez::daily::board`）

`optional<vector<TripleFlip>>`。各要素が三つのセル。不能なら `nullopt`。最短性は保証しない。二行二列以上では必ず可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeCornerBoardFlips.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=three_corner_board_flips({"00","00"},{"11","10"});
    assert(s && s->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

上から最終二行まで、一つの不一致を次行の二セルとともに反転して確定する。残り二行は左から最終二列まで確定できる。最後の正方形で不一致数が $3,4$ なら三つの不一致を反転し、$1,2$ なら不一致一つと一致二つを反転する。$4\to1\to2\to3\to0$ の中の経路で終了する。

## 計算量と契約

時間・空間 $O(HW)$。最終ブロックは高々四手。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
