---
title: 二値1セルを覆う最少水平・垂直区間数
documentation_of: ../../daily/algorithm/MudPlankCover.hpp
---

二値盤面に対し、1 のセルだけを通る水平または垂直な直線状の板を置き、すべての 1 を覆う最少枚数を求める。板同士は交差してよい。

## API

`mud_plank_cover(mud)`（名前空間 `eez::daily::board`）

`vector<MudPlank>` で最小解を返す。各板の `from,to` は**両端を含む**セル座標。0 のセルや盤外には出ない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MudPlankCover.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=mud_plank_cover({"010","111","010"});
    assert(p.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

どの板も同一直線上の 1 の最大連続区間まで延ばしてよい。横区間と縦区間を二部グラフの頂点、各 1 セルに対応する交差を辺とすると、板集合が全セルを覆うことと頂点被覆であることが同値。最小頂点被覆から選んだ実区間を復元する。

## 計算量と契約

1 の数 $M$、最大連続区間の総数 $V$ として時間 $O(HW+M\sqrt V)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
