---
title: 高さ下限・累積重み制約付きスタック順序の余裕最大化
documentation_of: ../../daily/algorithm/GuardStackMargin.hpp
---

## 問題

荷物ごとの高さ・重さ・上に載せられる限度と必要高さに対し、指定高さに達する積み方で全段の耐荷重の余裕の最小値を最大化する。

## API

`guard_stack_margin(boxes,required)` は最大余裕と下からの荷物番号列、不能なら `nullopt`を返す。

荷物は20個以下、必要高さは正。余裕が負になる積み方は不可。同じ荷物は一度だけ。

## 計算量

N は入力要素数。 時間 $O(N2^N)$、領域 $O(2^N)$。

## なぜ正しいか

使った集合が同じなら全段の余裕の最小値が大きい積み方が常に有利。新しい荷を最上段に足すと既存の最小余裕から新しい重さを引き、新しい荷の耐荷重と比較すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GuardStackMargin.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=guard_stack_margin(std::vector<GuardCrate>{ {2,4,8},{3,2,6} },5); assert(a && a->margin==6);
}
~~~
{% endraw %}
