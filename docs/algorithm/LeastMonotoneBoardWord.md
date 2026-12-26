---
title: 右・下移動で読む最小の盤面文字列
documentation_of: ../../daily/algorithm/LeastMonotoneBoardWord.hpp
---

同じ行幅の文字盤に対し、左上から右か下に一歩ずつ進み右下まで読む。始終点を含む文字列の辞書順最小値を求める。

## API

`least_monotone_board_word(g)`。各セルは1バイト、比較は unsigned char の大小順。非空長方形に限る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LeastMonotoneBoardWord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(least_monotone_board_word({"ba","ca"})=="baa");
}
~~~
{% endraw %}

## 正当性

同じ長さの経路を比較するとき、より小さい接頭辞がある限り大きい接頭辞の先は最適解にならない。各対角線で最小接頭辞の末尾になれるセルだけを残して次の文字を決める。

## 計算量・制約

時間 $O(HW)$、追加領域 $O(\min(H,W))$（返り値を除く）。
