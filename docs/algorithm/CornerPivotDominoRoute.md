---
title: 二マスの棒を右・下移動と支点回転で運ぶ
documentation_of: ../../daily/algorithm/CornerPivotDominoRoute.hpp
---

壁付き盤面で水平または垂直のドミノを、右・下への一マス平行移動と、左上セルを支点とする九十度の回転だけで目標姿勢へ運ぶ最短手順を求める。

## API

`corner_pivot_domino_route(field,from,target)`（名前空間 `eez::daily::board`）

`DominoPose{anchor,vertical}` の支点は上または左のセル。`optional<string>` の `R,D,T` は右・下・回転。支点の右下を含む $2\times2$ 全体が空いたときのみ回転できる。開始・終了姿勢が盤外・壁なら `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerPivotDominoRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=corner_pivot_domino_route({"..",".."},{{0,0},false},{{0,0},true});
    assert(v && *v=="T");
}
~~~
{% endraw %}

## 判定の根拠

支点と向きで占有セルが決まる。専用の三種類の合法手をすべて辺として幅優先探索する。短い距離から探索するため、最初に届くときの親ポインタ列が最短。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
