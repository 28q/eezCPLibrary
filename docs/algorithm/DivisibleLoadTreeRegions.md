---
title: 成分重み総和が指定値の倍数となる木の最大分割数
documentation_of: ../../daily/algorithm/DivisibleLoadTreeRegions.hpp
---

## 問題

整数荷重の付いた木の道路を取り除き、各連結区域の荷重和が指定の正整数で割り切れるようにする。得られる最大区域数と切断辺を求める。

## API

`divisible_load_tree_regions(parent,load,k)`。根の親は -1、荷重は符号付き 64 bit、$k$ は正の 32 bit 整数。戻り値は取り除く辺の子側の番号列（区域数はその長さ + 1）。全体和が割り切れない場合は `nullopt`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

ある辺を切った下側が有効な区域から成るなら、元の子部分木の総和も必ず $k$ の倍数。逆にその条件を満たす全ての辺を切ってよい。切り離す荷重和は $0\bmod k$ なので、残る各区域の和も割り切れ、切れる辺を全て使った最大分割になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DivisibleLoadTreeRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto cuts=divisible_load_tree_regions({-1,0,1,1},{3,-1,1,3},3);
    assert(cuts && cuts->size()==2);
}
~~~
{% endraw %}
