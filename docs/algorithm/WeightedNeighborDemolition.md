---
title: 残っている隣接頂点の重み和の最大値を最小にして全頂点を撤去する
documentation_of: ../../daily/algorithm/WeightedNeighborDemolition.hpp
---

## 問題

各頂点を一度ずつ消す。消す瞬間に残る隣の重み和の、全手順における最大値が最小の順を求める。

## API

`weighted_neighbor_demolition(weight, edges)`。非負の `uint32_t` 頂点重み、自己ループなし。多重辺は本数分の費用とする。`{peak,order}` は 0 始まりの頂点順。空の最大料金は 0。

## 計算量

$N$ 頂点、$M$ 辺に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

残った頂点の中で、今消す費用が最小のものを選ぶ。どの順序でも最初の一手はこの金額以上であり、この頂点を早く消しても以降の費用は増えない。後の任意の最適順序からこの一手を先頭に移せば最大値を悪化させないので、貪欲の反復は最適である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedNeighborDemolition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=weighted_neighbor_demolition({3,1,4},{{0,1},{1,2}});
    assert(r.peak==1 && r.order.size()==3);
}
~~~
{% endraw %}
