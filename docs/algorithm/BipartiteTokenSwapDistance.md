---
title: 二部の反対側との交換だけで駒を整列する
documentation_of: ../../daily/algorithm/BipartiteTokenSwapDistance.hpp
---

## 問題

各位置の所属する岸と、異なるラベルの配置 $P,Q$ が与えられる。反対の岸にある2駒のみを交換できるときの最少回数を求める。

## API

`bipartite_token_swap_distance(p,q,shore)` は最短交換回数、または不可能を返す。

shore は0/1。交換グラフは完全二部で、同じ岸だけの交換は不可。ラベルは相異なる int。長さまたはラベル集合が不一致なら nullopt。手順は出力しない。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

無制約交換の下界は置換の各巡回の（長さ−1）の合計。両岸を含む巡回は境界で異岸の隣接要素を選んで分割し、この下界だけで解消できる。一方の岸だけで閉じた非自明巡回は、外との結合を最低1回必要とする。反対岸の同種巡回と対にすれば1回の結合で両者を混合巡回にでき、余ったものは反対岸の固定点を一時使用する。余分な交換回数は、岸別の単色非自明巡回数の大きい方の2倍。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BipartiteTokenSwapDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1,2,3},q{1,0,3,2},side{0,0,1,1};
    assert(bipartite_token_swap_distance(p,q,side)==4);
}
~~~
{% endraw %}
