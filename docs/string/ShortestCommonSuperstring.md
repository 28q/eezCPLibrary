---
title: 最短共通超文字列
documentation_of: ../../daily/string/ShortestCommonSuperstring.hpp
---

## 問題

文字列の集合に対して、すべてを連続部分文字列として含む最短のバイト列を1つ求める。

## API

名前空間は `eez::daily`。

- `shortest_common_superstring(words)`：`span<const string_view>` の各要素を含む最短解を返す。同じ長さの解の中で辞書順最小とは限らない。
- 空文字列・重複・他の入力に含まれる文字列は除く。残り $K$ が $18$ を超えるか、残りの総長が `INT_MAX` 以上になると `std::length_error`。上限は元の入力数ではなく、除外後にかかる。空集合または空文字列のみなら空文字列を返す。

~~~cpp
#include "daily/string/ShortestCommonSuperstring.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"abc", "cde", "bc", "abc"};
    assert(eez::daily::shortest_common_superstring(words) == "abcde");
}
~~~

## 計算量

入力数 $W$、総長 $L$ に対して時間 $O(W(L+1)+K^2 2^K)$。$L$ は除外前の総長。入力数 $W=0$ では定数時間。
追加空間は $O(L+K2^K)$。
