---
title: 隣接セル間の単位移送による二非負整数行列一致の最小費用
documentation_of: ../../daily/algorithm/GridStoneRedistribution.hpp
---

非負整数盤面 $P,Q$ に対し、一回に一個の石を上下左右の隣接セルへ運んで $P$ を $Q$ にする最少移動回数を求める。壁や容量制限はない。

## API

`grid_stone_redistribution(p,q,unit_limit=128)`（名前空間 `eez::daily::board`）

`StonePlan` の `verdict,steps,routes`。`routes` の一対は一個の余った石を対応する不足セルまで任意のマンハッタン最短路で運ぶ意味。総数不一致は `impossible`、余剰個数が上限を超えると `unit_limit`（到達自体は可能）。`unit_limit` は $0$～$2000$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GridStoneRedistribution.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=grid_stone_redistribution({{2,0},{0,0}},{{0,0},{0,2}});
    assert(p.verdict==StoneVerdict::solved && p.steps==4);
}
~~~
{% endraw %}

## 判定の根拠

どんな移送も余剰から不足への経路群と循環に分解でき、循環は捨ててよい。一個を運ぶ距離の下界はマンハッタン距離。余剰・不足を個数分並べて最小費用割当を解き、割当ごとに最短路を使えば下界を達成する。途中セルの在庫にかかわらず、運搬中の一個をそのまま次へ送れる。

## 計算量と契約

余剰個数を $K$ として時間 $O(HW+K^3)$、追加空間 $O(K^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
