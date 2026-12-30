---
title: 同方向命令に対する二つの格子状態の最短合流命令列
documentation_of: ../../daily/algorithm/PairedMazeCommands.hpp
---

壁付き格子の二点に対し、二人に毎回同じ上下左右の命令を出し、同じセルに到達させる最短命令列を求める。移動先が壁か盤外の人だけがその場に残る。

## API

`paired_maze_commands(field,first,second,max_states=500000)`（名前空間 `eez::daily::board`）

`MazePlan`。`commands` は最短の `URDL` 文字列。到達不能 `impossible` と状態数上限による未判定 `state_limit` を区別する。初期位置の順を入れ替えても同じ問題。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PairedMazeCommands.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=paired_maze_commands({"..."},{0,0},{0,2});
    assert(p.verdict==MazeVerdict::solved && p.commands.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

二人の床セルの非順序対を一状態とする。各命令の結果が一意なので四遷移を幅優先探索すれば、初めて一致する位置に入る経路が最短。二人を交換しても移動規則は不変なので非順序の記録で候補を失わない。

## 計算量と契約

訪問状態数 $S$ は床数 $F$ に対して $O(F^2)$。順序付き辞書を用い、$S\ge2$ で時間 $O(HW+S\log S)$、空間 $O(HW+S)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
