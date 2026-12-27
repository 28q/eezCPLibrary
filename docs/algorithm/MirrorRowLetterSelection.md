---
title: 各行から一文字ずつ取り辞書順最小の回文と選択列を返す
documentation_of: ../../daily/algorithm/MirrorRowLetterSelection.hpp
---

文字格子の各行から一つずつ文字を選び、上から順に連結して回文を作る。可能ならバイトの昇順で辞書順最小の回文と各行で選んだ列を求める。

## API

`mirror_row_letter_selection(board)`。空行列の結果は空の回文。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MirrorRowLetterSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("bz"); b.emplace_back("az");
    auto z=mirror_row_letter_selection(b); assert(z && z->word=="zz" && z->columns[0]==1);
}
~~~
{% endraw %}

## 正当性

対称位置の二行は同じ文字を選ぶ必要があり、それ以外の行対とは独立。外から共通文字の最小を選べば辞書順最小になる。

## 計算量・制約

時間 $O(H(W+256))$、追加空間 $O(H+256)$。
