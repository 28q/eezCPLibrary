---
title: 疎な障害物付き巨大格子の方向指定移動クエリ
documentation_of: ../../daily/algorithm/SparseWallCommandWalk.hpp
---

巨大な長方形の盤、壁の座標列、初期位置が与えられる。各コマンドで指定方向に指定歩数まで進み、壁・盤端直前で止まる。各コマンド後の座標を求める。

## API

`sparse_wall_command_walk(h,w,walls,start,commands)`。`WallWalkCommand{direction,steps}` は URDL と非負 int。壁の重複を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseWallCommandWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=sparse_wall_command_walk(4,9,{{0,6}},{0,1},{{'R',20},{'D',1}});
    assert((p==std::vector<Cell>{{0,5},{1,5}}));
}
~~~
{% endraw %}

## 正当性

横移動では同じ行、縦移動では同じ列の壁しか最初の衝突になれない。整列した壁リストで直前または直後を二分探索し、そこまでの空き距離と指示歩数の小さい方だけ移動する。

## 計算量・制約

壁数 $M$、指示数 $Q$ に対し時間 $O((M+Q)\log(M+2))$、領域 $O(M+Q)$。
