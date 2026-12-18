---
title: 重複要素がある列の隣接交換距離
documentation_of: ../../daily/string/AdjacentSwapStringDistance.hpp
---

## 問題

2つの列に対して、隣り合う要素の交換だけで片方をもう片方に変えるための最小回数と、各要素の対応を求める。

## API

- `eez::daily::adjacent_swap_distance(from,to)`：2つのバイト列または同じ整数型の `span` を渡す。多重集合が異なれば `nullopt`。
- `swaps` は最小回数。 `source_indices[j]` は、結果の第 $j$ 要素に対応する入力の0始まり添字。
- 同じ値の中では元の順序を保って割り当てる。入力長 $N$ に対し $N(N-1)/2$ が符号なし64ビットに収まること。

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

長さ $N$ に対して時間 $O(N\log(N+1)+1)$、空間 $O(N+1)$。対応する元添字を並べ、その転倒数を求める。
