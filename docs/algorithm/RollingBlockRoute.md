---
title: 1×1×2 直方体の転がりによる姿勢付き格子最短路
documentation_of: ../../daily/algorithm/RollingBlockRoute.hpp
---

穴のある盤面で $1\times1\times2$ の直方体を一面ずつ上下左右に転がす。始点で立った状態から、終点で立つまでの最短手順を求める。

## API

`rolling_block_route(field,start,goal)`（名前空間 `eez::daily::board`）

`optional<string>` に最短の `URDL`。`#` は穴、`.` は床。横たわるときは両セルが床である必要がある。橋・スイッチ・脆い床は対象外。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RollingBlockRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=rolling_block_route({"...."},{0,0},{0,3});
    assert(v && *v=="RR");
}
~~~
{% endraw %}

## 判定の根拠

姿勢は直立・水平方向に寝る・垂直方向に寝るの三つ。占有領域の左上と姿勢で状態が決まり、転がしは四方向それぞれで一意。占有セルが床である遷移だけ幅優先探索する。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
