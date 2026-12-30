---
title: 二変数の容量設定・零化・最大移送による最短状態変換
documentation_of: ../../daily/algorithm/TwoJugTransfer.hpp
---

## 問題

水差し2つの容量と初期・目標水量の組が与えられる。満たす・空にする・片方が空または他方が満杯になるまで注ぐ操作で、最短の手順を求める。

## API

`two_jug_transfer(capacity,from,to,max_states=200000)` は最短操作列、または不可能を返す。

水量は uint32_t。JugMove は fill_a/b, empty_a/b, pour_a_b/b_a の6種類。容量超過は invalid_argument、探索上限超過は length_error で不可能と区別する。初期状態は容器の中間水量でもよい。

## 計算量

$S$ は探索で訪れた水量対の数。最大でも容量和に比例する。 時間 $O(S\log S)$、領域 $O(S)$。

## なぜ正しいか

1手のあと、少なくとも片方は空または満杯となる。容量の積を確保せず、その境界上で実際に現れた状態だけを幅優先探索する。状態を両方の水量で表すため、目標を同時に満たす最少回数を答えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoJugTransfer.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=two_jug_transfer({3,5},{0,0},{3,2});assert(s && s->size()==2);
}
~~~
{% endraw %}
