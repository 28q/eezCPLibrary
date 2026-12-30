---
title: 列ごとの到達個数指定を満たす有向格子遷移行列の最小高さ
documentation_of: ../../daily/algorithm/FallingBallChutes.hpp
---

各列の上端から一個ずつ落ちる玉を `/` と逆スラッシュで一行一列ずつ横へ送る。指定された着地数を実現する最少行数の板を求める。

## API

`falling_ball_chutes(counts)`（名前空間 `eez::daily::board`）

列の両端には斜板を置かず、最終行はすべて空き。`.` は直進。必要なら玉を同じ列へ合流させてよい。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingBallChutes.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto g=falling_ball_chutes({1,0,2}); assert(g && g->size()==2 && (*g)[0][1]==char(92));
}
~~~
{% endraw %}

## 判定の根拠

到着先を左から並べ、出発順に対応させる。交差する二対応を入れ替えても最大横移動量は増えないので、最大変位が必要高さの下界。各玉を初行から目的列の方へ最短で送れば、経路は交差せず同じ行・セルで逆向きの板を要求しない。

## 計算量と契約

幅 $W$、出力行数 $H$ として時間・返値領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
