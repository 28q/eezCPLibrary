---
title: 連続部分文字列として現れない最短語
documentation_of: ../../daily/string/ShortestAbsentSubstring.hpp
---

## 問題

テキストと使用できるバイトの集合に対して、そのバイトだけからなる語でテキストの連続部分文字列として現れないもののうち、最短・辞書順最小の語を求める。

## API

- `eez::daily::shortest_absent_substring(text,alphabet)`：答えを返す。 `alphabet` の重複・順序は無視し、空集合なら `nullopt`。
- 辞書順は符号なしバイト順。連続区間だけを数えるので、要素を飛ばして現れるかどうかは関係しない。

~~~cpp
#include "daily/string/ShortestAbsentSubstring.hpp"
#include <cassert>
int main() {
    const auto missing = eez::daily::shortest_absent_substring("abab", "ba");
    assert(missing && *missing == "aa");
}
~~~

## 計算量

テキスト長 $N$、記号集合の入力長 $A$ に対して時間 $O(N\log(N+1)+A+256)$。
記号が1種類なら時間 $O(N+A+256)$。複数種類では接尾辞木上を辞書順の幅優先で探索する。
