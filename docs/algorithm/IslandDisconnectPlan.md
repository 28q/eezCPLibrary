---
title: 二値セル集合の四連結成分数を1以外にする最少頂点削除
documentation_of: ../../daily/algorithm/IslandDisconnectPlan.hpp
---

四近傍の二値盤面に対し、陸を一セルずつ海に変え、島の数を一以外（零を含む）にする最少の削除集合を求める。

## API

`island_disconnect_plan(p)`（名前空間 `eez::daily::board`）

空なら既に島数が一ではない。返るセル数は $0,1,2$ のいずれか。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IslandDisconnectPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=island_disconnect_plan({"111"});
    assert(p.size()==1 && p[0].c==1);
}
~~~
{% endraw %}

## 判定の根拠

島が一個なら、陸が一・二セルの場合を除き、一手で分離できることは格子グラフに関節点があることと同値。関節点のない三セル以上の連結グラフでは、走査順最初の陸セルは上・左が空なので次数高々二。その隣接セルを消すと元のセルが孤立し、別の陸も残る（三セルの連結格子には必ず関節点がある）。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
