---
title: 隣接交換を含む編集距離
documentation_of: ../../daily/string/DamerauLevenshtein.hpp
---

## 問題

バイト列 $A,B$ に対して、挿入・削除・置換・隣接する2文字の交換を各1回と数え、$A$ を $B$ に変える最小回数を求める。
同じ位置付近を複数回編集できる非制限版であり、OSA（Optimal String Alignment）距離とは異なる。

## API

- `eez::daily::damerau_levenshtein(a,b)`：最小操作回数を `size_t` で返す。入力型は `std::string_view`。比較も隣接交換もバイト単位で、UTF-8 のコードポイント単位ではない。埋め込み NUL を含む列では長さが正しいビューを渡す。操作列の復元は行わない。

~~~cpp
#include "daily/string/DamerauLevenshtein.hpp"
#include <cassert>
int main() {
    assert(eez::daily::damerau_levenshtein("CA", "ABC") == 2); // CA -> AC -> ABC
    assert(eez::daily::damerau_levenshtein(std::string_view("a\0", 2),
                                            std::string_view("\0a", 2)) == 1);
}
~~~

## 計算量

$$N=\lvert A\rvert, M=\lvert B\rvert$$ が正なら、時間・空間ともに $$O(NM)$$。片方が空なら $$O(1)$$。
