---
title: 二値冪値の列圧縮・等値併合による行列一方向更新（2048）
documentation_of: ../../daily/algorithm/Tile2048Swipe.hpp
---

空マスまたは二の冪のタイルからなる盤面に対し、上下左右の一方向へのスワイプで得られる盤面と得点を求める。ランダムなタイルの出現は含めない。

## API

`tile_2048_swipe(p,direction)`（名前空間 `eez::daily::board`）

`Tile2048Board` は `vector<vector<uint64_t>>`、`0` が空き。方向は `U,R,D,L`。`Swipe2048Result` の `board,changed,score` が次盤面・変化の有無・合体得点。合体後の値が表現不能なら `overflow_error`、得点合計だけのあふれは `score=nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/Tile2048Swipe.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=tile_2048_swipe({{2,2,4,0}},'L');
    assert(p.board[0][0]==4 && p.board[0][1]==4 && p.score==4);
}
~~~
{% endraw %}

## 判定の根拠

各線で進行方向の端から非零タイルを並べる。先頭二つが等しければ合体させて両方消費し、異なれば先頭のみを確定する。この順に確定済みのタイルを再比較しなければ一手中の二重合体は起こらない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
