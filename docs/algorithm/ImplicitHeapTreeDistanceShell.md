---
title: 巨大な番号付き二分木の指定距離にある駅数
documentation_of: ../../daily/algorithm/ImplicitHeapTreeDistanceShell.hpp
---

## 問題

頂点番号 1 から N までで親が番号の半分の切り捨てである木を考える。X からちょうど K 辺離れた頂点数を、木を展開せず求める。

## API

`implicit_heap_tree_distance_shell(n,x,k)`。引数と結果は `uint64_t`。$1\le x\le n$、$k\ge0$。$n=2^{64}-1$ にも対応する。

## 計算量

時間 $O(\log N)$、追加空間 $O(1)$。

## なぜ正しいか

目的頂点との最近共通祖先を $x$ から順に遡る。各祖先で必要な深さにある子孫は連続する番号の区間であり、直前に来た子の部分木を除けば重ならない。積を作る前の右シフトで範囲外を判定する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ImplicitHeapTreeDistanceShell.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(implicit_heap_tree_distance_shell(10,2,2)==4);
}
~~~
{% endraw %}
