---
title: 同行・同列グラフの連結成分ごとの一点を残す最大削除数
documentation_of: ../../daily/algorithm/SharedLineStoneRemoval.hpp
---

整数格子の石から、同じ行または同じ列に別の残存石があるものを一個ずつ取り除く。取り除ける最大個数と実行可能な順序を求める。

## API

`shared_line_stone_removal(stones)`。座標には負値も使える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SharedLineStoneRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=shared_line_stone_removal({{0,1},{0,2},{3,2},{9,9}}); assert(p.erase.size()==2 && p.keep.size()==2);
}
~~~
{% endraw %}

## 正当性

同一線上の石を結んだグラフでは各成分の最後の石を消せない。一線につき最初の石だけに他を結んでも連結性は同じ。得られる探索木を子から親の順で消せば親がまだ残っており、代表一つ以外をすべて消せる。

## 計算量・制約

$N$ 個の石に対し時間 $O(N\log N)$、空間 $O(N)$。
