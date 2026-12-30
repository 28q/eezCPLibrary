---
title: 横・斜め隣接を禁止する格子最大重み独立集合
documentation_of: ../../daily/algorithm/ExamSeatingLayout.hpp
---

使える座席と席別の非負価値に対し、真横または斜め隣に同時着席しない制約で価値合計が最大の座席集合を求める。縦に隣り合うことは許す。

## API

`exam_seating_layout(usable,weight={})`（名前空間 `eez::daily::board`）

`usable` は `1` が座れる席。`ExamSeating{profit,chosen}` が最大値と座標。費用省略時は最大人数。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExamSeatingLayout.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=exam_seating_layout({"11","11"});
    assert(p.profit==2 && p.chosen.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

二席間の競合は必ず偶数列・奇数列の間なので二部グラフになる。独立集合の補集合は頂点被覆であり、重み付き被覆は頂点から端点への容量を価値、競合辺の容量を全価値超とする最小カットで求められる。被覆の反対側を選んだ席として返す。

## 計算量と契約

座席セル数 $N=HW$。一般容量の Dinic で最悪時間 $O(N^3)$、空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
