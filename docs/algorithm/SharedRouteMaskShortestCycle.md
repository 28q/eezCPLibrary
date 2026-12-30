---
title: 頂点ビットマスクの共通ビットを辺とするグラフの最短閉路
documentation_of: ../../daily/algorithm/SharedRouteMaskShortestCycle.hpp
---

## 問題

駅ごとの64ビットマスクが与えられる。共通の立ったビットを一つ以上持つ異なる駅を結ぶ単純無向グラフで、最短の単純閉路長を求める。

## API

`length(masks)` は `optional<int>` を返す。頂点ラベルは 64 ビット。頂点対が複数のビットを共有しても辺は一本であり、長さ二の閉路にはならない。

## 計算量

ビット幅 $B=64$ として時間 $O(NB+B^3)$、空間 $O(B^2)$。

## なぜ正しいか

同一ビットが三頂点に現れれば三角形があり、答えは三。そうでなければ全ビット出現回数は高々 $2B$ で、ゼロでないラベルの頂点も $2B$ 個以下。これだけでグラフを構成し各頂点を始点に BFS して、探索木辺でない辺でできる閉路候補を最小化する。任意の最短閉路上の頂点を始点にしたとき最短長を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedRouteMaskShortestCycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{3,6,28,9};assert(SharedRouteMaskShortestCycle::length(a)==4);
}
~~~
{% endraw %}
