---
title: 固定ナイトの利きを避けるキングの最短経路を求める
documentation_of: ../../daily/algorithm/KnightThreatKingRoute.hpp
---

AからBへ八近傍を1歩で進む。Zのマスとナイトの利くマスには入れないが、出発点と目的地は例外とする。最短手数と一経路を求める。

## API

`knight_threat_king_route(board)`。A/Bを各一つ置く。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightThreatKingRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("AB");assert(knight_threat_king_route(b)->size()==2);
}
~~~
{% endraw %}

## 正当性

各騎士の固定8候補を先に禁止してから、許されたセルのみで等長辺の幅優先探索を行う。親を引けば最短の一例になる。

## 計算量・制約

時間・空間 $O(HW)$。
