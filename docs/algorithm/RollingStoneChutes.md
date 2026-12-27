---
title: 固定壁と丸石のある落石盤に列から石を追加する
documentation_of: ../../daily/algorithm/RollingStoneChutes.hpp
---

指定した列の上端から石を落とす。下が空なら落ち、下が固定壁か盤外なら止まる。下が丸石なら横と斜め下が空いている側へ左優先で転がる。各投入後の停止位置と盤面を求める。

## API

`RollingStoneChutes ch(board); ch.drop(column); ch.board()`。.は空、Xは固定壁、Oは丸石。並行投入はしない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RollingStoneChutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RollingStoneChutes ch({"...","...","..."}); assert((ch.drop(1)==Cell{2,1})); assert((ch.drop(1)==Cell{2,0}));
}
~~~
{% endraw %}

## 正当性

投入列別に前回の下降経路を保存し、塞がれた末尾を取り除く。残った位置まで以前の下降は合法なまま。斜めに入る先が空のまま横だけが新たに石で塞がることはない（その石は真下へ落ちる）。もともと選べなかった優先側が後で空くこともない。

## 計算量・制約

初期化 $O(HW)$。一投入の最悪時間 $O(H)$、保存空間 $O(HW)$。経路の変わらない接頭部分を再走査しない。
