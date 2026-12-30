---
title: 格子の機能グラフで指定終点へ到達させる最少方向変更
documentation_of: ../../daily/algorithm/ArrowGridReroute.hpp
---

上下左右の矢印と壁からなる格子に対し、いくつかのセルの矢印を一度ずつ書き換え、始点から矢印に従うと終点に着くようにする。最小の変更数を求める。

## API

`arrow_grid_reroute(field,start,goal)`（名前空間 `eez::daily::board`）

`optional<ArrowPlan>`。`path` は通るセル、`changes` は `{cell,direction}`。変更数を最小化し、同数なら経路長も最小化。壁は `#`、矢印は `URDL`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowGridReroute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=arrow_grid_reroute({"LLL"},{0,0},{0,2});
    assert(p && p->changes.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

固定変更で成功する経路は終点までループしない。一つのセルから出る辺は一回だけ使うので、元の矢印に沿う辺に費用零、それ以外の辺に一を置いた最短単純路と同値。変更数と移動数を辞書順に最小化し、違う向きを使ったセルだけを書き換える。

## 計算量と契約

セル数 $N=HW\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
