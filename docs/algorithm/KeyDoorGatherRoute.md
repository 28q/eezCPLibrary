---
title: ラベル集合の収集状態と進入条件付き格子最短路
documentation_of: ../../daily/algorithm/KeyDoorGatherRoute.hpp
---

壁付き迷路に英小文字 a～f の鍵と対応する A～F の扉がある。始点から、存在する種類の鍵をすべて回収する最短経路を求める。

## API

`key_door_gather_route(field,start,max_states=300000)`（名前空間 `eez::daily::board`）

床 `.`、壁 `#`。同じ種類の鍵は一つ取ればよく、対応鍵のない扉は通れない。始点が鍵なら初めから取得。`KeyDoorPlan{verdict,commands}` は `solved,impossible,state_limit` を区別する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KeyDoorGatherRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=key_door_gather_route({".aAb"},{0,0});
    assert(p.verdict==KeyDoorVerdict::solved && p.commands=="RRR");
}
~~~
{% endraw %}

## 判定の根拠

現在位置と既に持つ鍵の 6 bit マスクで、今後通行できる床・扉が決まる。四方向の合法な移動を幅優先探索する。初めて全種類を得た時点での移動数が最短。

## 計算量と契約

訪問状態数 $S\le64HW$ に対し、$S\ge2$ で時間 $O(HW+S\log S)$、空間 $O(S)$（辞書で訪問済みを管理）。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
