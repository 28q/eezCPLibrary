---
title: 内壁一枚の撤去で最大の部屋を作る
documentation_of: ../../daily/algorithm/CastleWallMerge.hpp
---

壁マスクの長方形盤面に対し、内壁を高々一枚撤去した後の最大連結部屋の面積と撤去例を求める。

## API

`castle_wall_merge(wall)`（名前空間 `eez::daily::board`）

`rooms,largest_before,largest_after,removed` を返す。壁ビットは西 1・北 2・東 4・南 8。隣り合うセル間の指定は両側で矛盾してはならない。既に最適なら `removed` は空。特定問題の同順位出力順は課さない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CastleWallMerge.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=castle_wall_merge({{4,1}});
    assert(p.rooms==2 && p.largest_after==2 && p.removed);
}
~~~
{% endraw %}

## 判定の根拠

現在の部屋を塗り分け、サイズを求める。一枚の壁を取り除いて変化するのは、その壁の両側が別の部屋のときだけであり、新面積は二部屋の面積和。すべての内壁を一度ずつ見れば最適例が得られる。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
