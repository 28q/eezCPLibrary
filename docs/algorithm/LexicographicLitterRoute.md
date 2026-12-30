---
title: 指定セルの通過数とその隣接セルの通過数の辞書順最短路
documentation_of: ../../daily/algorithm/LexicographicLitterRoute.hpp
---

清潔な床・ごみ・壁からなる盤と始点・終点に対し、四近傍路で踏むごみ数をまず最小化し、同数ならごみの隣にある清潔な床の通過数を最小化する。両端は数えない。

## API

`lexicographic_litter_route(board,start,goal)`。床 .、ごみ g、壁 #。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LexicographicLitterRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=lexicographic_litter_route({".g."},{0,0},{0,2}); assert(p && p->first==1 && p->second==0);
}
~~~
{% endraw %}

## 正当性

移動先の状態に応じて非負の二成分重みを加える。辞書順は成分ごとの加算で保たれるので、ダイクストラ法で最小の組が確定する。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、空間 $O(S)$。
