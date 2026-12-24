---
title: 重力つき四目並べの合法な投入履歴
documentation_of: ../../daily/algorithm/GravityFourHistory.hpp
---

空の盤で先手・後手が交互に列を選び、石を底へ落とす。縦横斜めの四連で即終了する規則の下、目標盤を作れるかを判定する。

## API

`gravity_four_history(P,cap=2000000)`（名前空間 `eez::daily::board`）

6行7列以下、`o` が先手、`x` が後手、`.` は空。列の途中に空きがあれば不可能。`columns` が底詰めの投入順。状態上限は不可能と別に返す。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GravityFourHistory.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=gravity_four_history({"oxox","oxox"}); assert(r.verdict==FourVerdict::possible && r.columns.size()==8);
}
~~~
{% endraw %}

## 判定の根拠

各列で下から何個まで投入したかを混合進数の状態にする。次の石の色と手番が合う遷移だけを使い、最終盤以外での四連を禁止する。各合法ゲームはこのDAGの経路に対応する。

## 計算量と契約

各列の石数を $h_j$、状態数を $S=\prod_j(h_j+1)$ として時間 $O(SW(H+W))$、領域 $O(S+HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
