---
title: 互いを攻撃しないルークと上向き歩兵の配置容量を求める
documentation_of: ../../daily/algorithm/RookPawnSeparationCapacity.hpp
---

N×N盤にA個のルークを置く。ルークの行・列に他の駒を置けず、歩兵の真上に駒を置けない。共存できる歩兵数の最大と、希望個数の具体配置を求める。

## API

`rook_pawn_capacity(n,rooks)`、`rook_pawn_layout(n,rooks,pawns,output_limit=200000)`。配置不能は nullopt、復元出力上限は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookPawnSeparationCapacity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rook_pawn_capacity(5,2)==9); auto z=rook_pawn_layout(5,2,4); assert(z && z->pawns.size()==4);
}
~~~
{% endraw %}

## 正当性

A個のルークは相異なるA行・A列を占め、残る各列の歩兵数は空き行N−Aと、連続行を使えないための上限⌈N/2⌉の小さい方。0,2,4,...の行を可能なだけルークなしに残せば、すべての空き列でこの上限を同時に達成できる。

## 計算量・制約

容量時間・空間 $O(1)$、復元時間 $O(N+A+B)$、空間 $O(N+A+B)$（歩兵 $B$ 個）。
