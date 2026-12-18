---
title: 隣接交換による回文の最小構築
documentation_of: ../../daily/string/PalindromeAdjacentSwaps.hpp
---

## 問題

バイト列または整数列に対して、隣接する要素の交換で回文にするための最小回数と、その回文を求める。

## API

- `palindrome_adjacent_swaps(s)`：バイト列または整数の `span` を渡す。回文にできなければ `nullopt`。
- `swaps` は最小回数。`source_indices[j]` は回文の第 $j$ 要素に対応する入力の0始まり添字。
- 空列の最小回数は0。最大交換回数の上界 $N(N-1)/2$ が符号なし64ビットに収まらないときは例外。

~~~cpp
#include "daily/string/PalindromeAdjacentSwaps.hpp"
#include <cassert>
int main() {
    const auto p=eez::daily::palindrome_adjacent_swaps("aabb");
    assert(p && p->swaps==2 && p->source_indices[0]==0);
}
~~~

## 計算量

列の長さを $N$ として時間 $O(N\log N)$、追加領域 $O(N)$。

同じ値の要素を元の順序のまま対応させれば、左右対称となる相手は値ごとの両端から決まる。2組を比べると、左の元添字が小さい組を外側に置いても、その2組に関する転倒数は増えない。この順序で回文を作り、元添字の転倒数を求める。
