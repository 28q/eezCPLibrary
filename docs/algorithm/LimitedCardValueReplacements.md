---
title: 上書きできる枚数に上限がある値札で手札の総和を最大化する
documentation_of: ../../daily/algorithm/LimitedCardValueReplacements.hpp
---

各提案は手札から高々 $b$ 枚を選び、値を $c$ に上書きできる。使わない提案や同じ札への複数回の使用も許す。 最終的な手札の最大総和と、それを達成する元の順番の値列を返す。

## API

`limited_card_value_replacements(cards,offers)`。`offers` は `{個数,値}`、全値32ビット非負、手札枚数32ビット以下。

~~~cpp
#include "daily/algorithm/LimitedCardValueReplacements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{5,1,3}; auto p=limited_card_value_replacements(a,{ {1,4},{2,2} }); assert(p.sum==12);
}
~~~

## 正当性と計算量

手札 $N$ 個の元値と、提案ごとの $b$ 個の値を合わせたとき、最良値は上位 $N$ 個の和。元値を小さい順、提案を値の大きい順に処理し、改善できる間だけその枠を使えば、元の添字のまま上位 $N$ 個を実現できる。

手札 $N$、提案 $M$ として時間 $O(N\log N+M\log M)$、空間 $O(N+M)$。
