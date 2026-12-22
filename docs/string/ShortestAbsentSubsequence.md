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

テキスト長 $N$、記号集合の入力長 $A$、異なる記号数 $D$ とする。整数版では集合が空なら直ちに終了する。
集合の整列・重複除去とDPの初期化は、$A\ge2$ で $O(A\log A)$、1要素なら定数時間。その後の走査・復元は $D\ge2$ と $N>0$ で $O(N\log D)$、1種類ならテキスト長に線形。空のテキストでは初期化後に記号を1個返すだけ。作業領域は $O(N+A)$。バイト列版は符号なしバイトへの変換用コピーも作る。
