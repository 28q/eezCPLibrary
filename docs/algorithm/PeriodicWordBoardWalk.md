---
title: 指定語を繰り返し読む経路で終点に着く
documentation_of: ../../daily/algorithm/PeriodicWordBoardWalk.hpp
---

文字盤の四近傍を歩き、始点から読む文字が指定語を繰り返した無限列の接頭辞になるようにする。終点までの最少歩数を求める。

## API

`periodic_word_board_walk(board, word, start, goal)`。語は空でない。セルの再訪可。終点で語の途中でもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PeriodicWordBoardWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(periodic_word_board_walk({"abab"},"ab",{0,0},{0,3})==3);
}
~~~
{% endraw %}

## 正当性

語の各文字が相異なるなら盤の文字だけで現在の位相が一意に定まる。同じ文字が語に複数回出る場合は位置と位相を組にする。どちらも次に読むべき文字の隣マスだけをBFSで探索する。

## 計算量・制約

$S=HW$、語長 $L$。時間・空間は文字が相異なれば $O(S+L)$、一般には $O(SL)$。
