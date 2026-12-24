---
title: 隣接二マスへの同時加算で一致させる
documentation_of: ../../daily/algorithm/DominoUnitAdditionPlan.hpp
---

符号付き整数の盤面 $P,Q$ に対し、一手で上下左右に隣接する異なる二セルに同時に $1$ を加え、$Q$ に一致できるかを判定する。

## API

`domino_unit_addition_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<DominoAdditionPlan>`。`moves` は必要手数、`runs` の `{a,b,repeat}` は選ぶ辺と反復数。形や到達条件が合わなければ `nullopt`。同時に二セルを増やすので手数は全増分の半分に固定される。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DominoUnitAdditionPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=domino_unit_addition_plan({{0,0,0}},{{1,2,1}});
    assert(p && p->moves==2);
}
~~~
{% endraw %}

## 判定の根拠

必要増分が負なら不可。盤面を市松に二色化し、黒セルの需要を左、白セルの需要を右に置く。隣接辺に流した整数流量がまさにその辺を使う回数なので、両側の全需要を飽和するフローがあることが必要十分。辺の流量を圧縮手順として取り出す。

## 計算量と契約

セル数 $N=HW$。頂点・辺はともに $O(N)$、一般容量の Dinic を用いる最悪時間 $O(N^3)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
