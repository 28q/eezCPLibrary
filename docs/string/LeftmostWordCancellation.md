---
title: 固定語の左端出現を繰り返し消す
documentation_of: ../../daily/string/LeftmostWordCancellation.hpp
---

## 問題

空でない語 $W$ がある間、現在の $P$ で最も左にある $W$ を消す。最後に残る列と削除回数を求める。

## API

`leftmost_word_cancellation(P,W)`（名前空間 `eez::daily`）。`LeftmostWordResult{remaining,deletions}`。$W$ が空なら `invalid_argument`。自己重なりする語も可。

## 判定と計算量

固定長の語では最初に右端が確定した出現が左端の出現。読み終えた部分は常に出現を含まないように保ち、新たな末尾一致だけを取り除く。出力の各位置に KMP の一致長を保存すれば削除直後も再走査不要。削除時に戻る一致長は高々語長であり、削った文字数に償却できる。

$N=\lvert P\rvert$。時間・領域 $O(N+\lvert W\rvert)$。

## 使用例

~~~cpp
#include "daily/string/LeftmostWordCancellation.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::leftmost_word_cancellation("daabcbaabcbc","abc");
    assert(w.remaining=="dab" && w.deletions==3);
}
~~~
