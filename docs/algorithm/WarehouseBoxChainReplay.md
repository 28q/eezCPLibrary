---
title: 格子上の隣接物体の連鎖平行移動のシミュレーション
documentation_of: ../../daily/algorithm/WarehouseBoxChainReplay.hpp
---

壁・床・1セル箱・作業駒の長方形を与える。駒は指示方向に進み、箱列はその直後が床の場合だけ全体を一マス押す。命令後の倉庫と押し操作数を求める。

## API

`warehouse_box_chain_replay(board,commands)`。# . O @ を使い、命令は ^ > v <。盤外は壁と同じ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WarehouseBoxChainReplay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=warehouse_box_chain_replay({"@OO.."},">>"); assert(v.board[0]=="..@OO" && v.pushes==2);
}
~~~
{% endraw %}

## 正当性

押せるのは同方向へ連続する箱の直後に床がある場合だけである。箱は同一なので、末尾の床を箱にし、先頭の箱の位置に駒を置くだけで全箱を一セル移した結果になる。

## 計算量・制約

命令数 $Q$ として時間 $O(HW+Q\max(H,W))$、空間 $O(HW)$。
