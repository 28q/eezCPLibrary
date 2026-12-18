---
title: 部分列として現れない最短列
documentation_of: ../../daily/string/ShortestAbsentSubsequence.hpp
---

## 問題

固定列 $S$ と許される記号の集合に対して、許された記号だけで作られ、$S$ の部分列として現れない最短の列を求める。
同じ長さの解では辞書順最小を返す。部分列の位置は連続でなくてよい。

## API

- `eez::daily::shortest_absent_subsequence(text,alphabet)`：2つの `std::string_view` を渡すと `std::optional<std::string>`、同じ整数型を要素とする2つの `std::span` を渡すと、その整数のベクトルを包んだ `std::optional` を返す。
- 記号集合の入力順・重複は無視する。各整数または符号なしバイトの大小で辞書順を定める。
- 記号集合が空なら `std::nullopt`（空列は常に部分列なので解がない）。テキストが空で記号集合が非空なら最小の記号1個。テキストに集合外の記号があってもよい。

~~~cpp
#include "daily/string/ShortestAbsentSubsequence.hpp"
#include <cassert>
int main() {
    const auto a = eez::daily::shortest_absent_subsequence("abba", "ba");
    assert(a && *a == "aaa");
}
~~~

## 計算量

テキスト長 $N$、記号集合の入力長 $A$、異なる記号数 $D$ に対し、
集合が非空の場合、整数版の時間は $O(A\log(A+1)+N\log(D+1))$。記号集合を整列して重複を除き、接尾辞ごとの最短長をDPする。作業領域は $O(N+A)$（整数版では空集合を直ちに処理）。バイト列版は符号なしバイトへの変換用コピーも作る。
