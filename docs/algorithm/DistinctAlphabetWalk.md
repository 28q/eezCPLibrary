---
title: 一度読んだ英字を再び読まずに歩ける最大長
documentation_of: ../../daily/algorithm/DistinctAlphabetWalk.hpp
---

英大文字からなる盤面と開始セルに対し、上下左右に1歩ずつ歩き、通過した各文字を高々1回だけ読む。開始セルを含む最大の長さを求める。

## API

`distinct_alphabet_walk(board,start)`。英大文字26種類。進行方向の制限はない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctAlphabetWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(distinct_alphabet_walk({"ABC","BAA"},{0,0})==3);
}
~~~
{% endraw %}

## 正当性

使用文字集合をビット集合にしてその場で未使用の隣文字だけを試す。文字が増えるため循環せず、集合と位置が同じ状態からは同じ最善長が得られる。

## 計算量・制約

$S=HW$、実際に訪れた異なる状態数を $V$ として平均時間・空間 $O(S+V)$。最悪では指数的。深さは26以下。
