---
title: 辺ラベル列が回文となるグラフ最短路
documentation_of: ../../daily/algorithm/PalindromeLabeledItinerary.hpp
---

## 問題

ラベル付き有向道を歩き、通るラベル列が回文となる始終点間の最少道路数。

## API

`palindrome_itinerary_length(n,arcs,s,t,state_limit)`。`MarkedArc{from,to,label}` は有向で `label` は 32 ビット符号なし整数。得られなければ `nullopt`。$N^2$ が上限（既定 4,000,000 状態）を超える場合は `length_error`。

## 計算量

時間 $O(N^2+M^2)$、空間 $O(N^2+M)$。

## なぜ正しいか

長さ 0 の経路と一辺の経路は回文。回文の両端を同じ標識の辺でそれぞれ一つ外側へ延ばせば再び回文であり、すべての非自明な回文はこの形を持つ。長さ 0 と 1 の順で探索を初期化した後、2 辺ずつ延ばすと最初の到達が最短となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromeLabeledItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<MarkedArc>e{{0,1,5},{1,2,8},{2,3,5}};
    assert(palindrome_itinerary_length(4,e,0,3)==3);
}
~~~
{% endraw %}
