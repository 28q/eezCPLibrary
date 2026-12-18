---
title: 部分列として現れない最短列
documentation_of: ../../daily/string/ShortestAbsentSubsequence.hpp
---

## 問題

固定列 $S$ と許される記号の集合に対して、許された記号だけで作られ、$S$ の部分列として現れない最短の列を求める。
同じ長さの解では辞書順最小を返す。部分列の位置は連続でなくてよい。

## API

- `eez::daily::shortest_absent_subsequence(text,alphabet)`：2つの `string_view`、または同じ整数型の `span` を渡す。
- 記号集合の入力順・重複は無視する。各整数または符号なしバイトの大小で辞書順を定める。
- 記号集合が空なら `nullopt`。テキストに許されない記号があってもよい。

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
時間 $O(A\log(A+1)+N\log(D+1))$、追加空間 $O(N+A+1)$。
