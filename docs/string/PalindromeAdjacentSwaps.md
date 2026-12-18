---
title: 隣接交換による回文の最小構築
documentation_of: ../../daily/string/PalindromeAdjacentSwaps.hpp
---

## 問題

バイト列または整数列に対して、隣接する要素の交換で回文にするための最小回数と、その回文を求める。

## API

- `palindrome_adjacent_swaps(s)`：`std::string_view` のバイト列または整数型の `std::span` を渡す。回文にできない（出現数が奇数の値が2種類以上）ときは `std::nullopt`。NUL を含む列は長さ付きビューで渡せる。
- `swaps` は最小回数。`source_indices[j]` は回文の第 $j$ 要素に対応する入力の0始まり添字。この並びで回文を復元できる。返すのは最小交換回数を達成する一例で、個々の交換操作や辞書順最小の回文は保証しない。
- 空列では費用0、添字列も空。入力長から計算した上界 $N(N-1)/2$ が符号なし64ビットに収まらなければ、個別の答えによらず `std::length_error`。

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
