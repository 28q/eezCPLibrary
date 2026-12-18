---
title: 重複要素がある列の隣接交換距離
documentation_of: ../../daily/string/AdjacentSwapStringDistance.hpp
---

## 問題

元の列と目標の列に対して、元の列を目標の列に変えるための隣接交換の最小回数と、目標の各要素に対応する元の添字を求める。

## API

- `eez::daily::adjacent_swap_distance(from,to)`：2つのバイト列または同じ整数型の `span` を渡す。文字の区別はバイト単位。長さまたは値ごとの出現回数が異なれば `nullopt`。
- `swaps` は最小回数。 `source_indices[j]` は、結果の第 $j$ 要素に対応する入力の0始まり添字。
- 同じ値の中では元の順序を保って割り当てる。2列とも空なら交換回数は0で、対応は空。同じ長さ $N$ に対して、最大交換回数の上界 $N(N-1)/2$ が `uint64_t` に収まらない場合は `length_error`。

~~~cpp
#include "daily/string/AdjacentSwapStringDistance.hpp"
#include <cassert>
int main() {
    const auto d = eez::daily::adjacent_swap_distance("baab", "abba");
    assert(d && d->swaps == 2);
    assert(d->source_indices[0] == 1);
}
~~~

## 計算量

長さ $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。$N\le1$ は定数時間・空間。対応する元添字を並べ、その転倒数を求める。
