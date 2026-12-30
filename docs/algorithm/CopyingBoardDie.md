---
title: 立方体の面の回転とセル・底面の値交換のシミュレーション
documentation_of: ../../daily/algorithm/CopyingBoardDie.hpp
---

盤上の数入りサイコロを指示どおり転がす。移動先が0なら底面の値を書き込み、0でなければセル値を底面に写してセルを0にする。各有効移動後の上面と最終状態を求める。

## API

`copying_board_die(a,start,commands,faces={})`。URDL、盤外移動は無視。facesは順に上・下・北・南・西・東。初期はすべて0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CopyingBoardDie.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=copying_board_die({{1,7,0}},{0,0},"RRLL");
    assert((x.tops==std::vector<std::int32_t>{0,0,0,0}&&x.board[0][1]==7));
}
~~~
{% endraw %}

## 正当性

サイコロの各向きに対する面の置換を一歩ずつ適用する。座標の更新と底面の転写は盤内への移動時だけ行う。面の値は転写されうるので固定された姿勢だけでは状態を表せない。

## 計算量・制約

指示長 $T$ に対し時間 $O(H+T)$（入力盤をコピーする場合 $O(HW+T)$）、領域 $O(HW+T)$（出力込み）。
