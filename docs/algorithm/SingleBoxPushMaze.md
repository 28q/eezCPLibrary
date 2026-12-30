---
title: 移動主体による一点の押し操作の最少回数（倉庫番）
documentation_of: ../../daily/algorithm/SingleBoxPushMaze.hpp
---

壁付き格子で作業者と箱一個の初期位置、および箱の目的地が与えられる。作業者は隣接セルへ歩き、箱の先が空いているときだけ直線に一マス押せる。必要な最小押下回数を求める。

## API

`single_box_push_maze(field,player,box,goal,max_states=200000)`（名前空間 `eez::daily::board`）

盤面は `.` が床、`#` が壁。`MazePlan{verdict,commands}` の `commands` は最短の**箱を押す方向**（`URDL`）で、間に入る歩行は含まない。`solved,impossible,state_limit` を区別。空き床以外の座標や初期の重なりは不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleBoxPushMaze.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=single_box_push_maze({"...."},{0,0},{0,1},{0,3});
    assert(p.verdict==MazeVerdict::solved && p.commands=="RR");
}
~~~
{% endraw %}

## 判定の根拠

現在の箱を壁とみなして作業者が歩ける全セルを求める。背後に立てて箱の前が床なら、その向きへの一押しを次の状態とする。押した直後の作業者位置は箱の旧位置。箱位置と作業者位置の組ごとにこの遷移を幅優先探索するため、無料歩行を数えず押下回数だけが最小になる。

## 計算量と契約

床数 $F$ に対し、押し後は作業者が箱の隣なので状態数 $S\le 4F+1$。時間 $O(HW+SF)$、空間 $O(HW+S)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
