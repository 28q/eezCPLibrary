---
title: 文字列集合の最長共通接頭辞と接頭辞グループ
documentation_of: ../../daily/string/StringSetLCP.hpp
---

## 問題

列の集合 $S_0,\ldots,S_{N-1}$ に対して、指定した 2 列の最長共通接頭辞の長さを求める。
また、指定列の先頭 $k$ 要素と同じ接頭辞をもつ列を辞書順でまとめて取得する。

## API

名前空間は `eez::daily`。

- `StringSetLCP(words, less={})`：列を辞書順に並べて前処理する。元の列を保持しない。空列・重複可。比較器 `less` の両方向が偽の値を同じ記号として扱う。
  `less` は厳密弱順序、入力の列数が `INT_MAX` を超えると `std::length_error`。
- `size()`：列数。`order()`：辞書順に並べた0始まりの入力ID列への参照。等しい列は元の ID 順。
- `rank(id)`：ID の辞書順順位。`lcp(a,b)`：2 つの ID の最長共通接頭辞長。
- `prefix_rank_range(id,k)`：指定の接頭辞を共有する全 ID が `order()` に占める半開区間。$0\le k\le |S_{id}|$。$k=0$ なら辞書順の全範囲 $[0,N)$。
  IDや指定した接頭辞長が範囲外なら `std::out_of_range`。

~~~cpp
#include "daily/string/StringSetLCP.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    using namespace std::literals;
    const eez::daily::StringSetLCP index(std::vector{"abca"sv, "x"sv, "ab"sv});
    assert(index.lcp(0, 2) == 2);
    const auto [l, r] = index.prefix_rank_range(0, 2);
    assert(r - l == 2 && index.order()[l] == 2);
}
~~~

## 計算量

列数を $N$、最大長を $L$ とする。
構築は最悪 $O(N(L+1)\log N)$。比較で長い共通接頭辞を繰り返し読むことがある。
領域は $O(N+(N/64)\log(N/64+1))$。
構築後は順位・LCP が $O(1)$、接頭辞区間が $N\ge2$ で $O(\log N)$（$N\le1$ または空の接頭辞は定数時間）。
