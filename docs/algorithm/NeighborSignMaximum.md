---
title: 隣り合う二数の符号反転で盤面和を最大化
documentation_of: ../../daily/algorithm/NeighborSignMaximum.hpp
---

整数盤で、辺を共有する二マスの符号を同時に反転できる。達成可能な最大の盤面和と、それを実現する操作列を求める。

## API

`neighbor_sign_maximum(P)`（名前空間 `eez::daily::board`）

入力は `int32_t`。`sum` は符号付き64ビット、`steps` は反転する隣接対。値が0のマスも操作可能。手数ではなく和を最適化する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NeighborSignMaximum.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=neighbor_sign_maximum({{-8,0},{1,2}}); assert(p.sum==11);
}
~~~
{% endraw %}

## 判定の根拠

符号変更の偶奇は偶数である必要がある。負数が奇数なら絶対値最小のマス一つだけ例外にすれば上界を達成し、0なら損失はない。全域木の葉側から必要な偶奇を親へ渡すと各辺一回以内で実現できる。

## 計算量と契約

時間・領域 $O(HW+H)$。`INT32_MIN` も64ビットに拡張してから絶対値を取る。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
