---
title: 任意行・列の反転による二値1セル数の最大化
documentation_of: ../../daily/algorithm/MaximumHeadsLineFlips.hpp
---

一行または一列をまとめて反転できる硬貨盤に対し、表の枚数の最大値と、それを実現する反転を求める。

## API

`maximum_heads_line_flips(P)`（名前空間 `eez::daily::board`）

`'1'` が表。短辺20以下で厳密解。超える場合は `nullopt`。`rows` と `columns` は一度ずつ反転する添字であり、手数は最小化しない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumHeadsLineFlips.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=maximum_heads_line_flips({"01","10"}); assert(p && p->heads==4);
}
~~~
{% endraw %}

## 判定の根拠

短辺側の反転集合を固定すると、残る各線は多数側が表になるように独立に選べる。短辺の反転はグレイ順に全列挙し、各線の表数を一箇所ずつ更新する。

## 計算量と契約

短辺 $S$、長辺 $L$ で時間 $O(HW+2^S(L+1))$、追加領域 $O(L)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
