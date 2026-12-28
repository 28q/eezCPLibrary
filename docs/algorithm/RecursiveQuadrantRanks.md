---
title: 四分割の大小順で一意に決まる盤の順位と逆座標を直接求める
documentation_of: ../../daily/algorithm/RecursiveQuadrantRanks.hpp
---

辺長2のD乗の正方形を繰り返し四分し、右上・右下・左下・左上の順に連続した小さい順位を割り当てる。盤全体を作らず一点の順位・順位からの座標を返す。

## API

`RecursiveQuadrantRanks(depth)` の `rank(cell),cell(rank)`。depth=0..30。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RecursiveQuadrantRanks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RecursiveQuadrantRanks z(2);Cell p{0,3};assert(z.rank(p)==0 && z.cell(0)==p);
}
~~~
{% endraw %}

## 正当性

各段の象限番号0,1,2,3が順位の四進数の一桁になる。逆変換はその桁から行・列の該当二進桁を読む。再帰的な大小条件がこれで必要十分に一致する。

## 計算量・制約

一回の変換は時間 $O(D)$、追加空間 $O(1)$。
