---
title: 各入力文字を末尾追加か末尾削除に使う列変換判定
documentation_of: ../../daily/string/OptionalBackspaceKeys.hpp
---

## 問題

キー列 $P$ が与えられる。各キーでその文字を入力するか、現在の末尾を 1 文字消す。空のときの削除は何もしない。最終結果を $Q$ にできるかを判定する。

## API

`optional_backspace_keys(P,Q)`（名前空間 `eez::daily`）。返す文字列の `T` は入力、`B` はバックスペース。操作列は元のキーと同じ長さ。

## 判定と計算量

後ろから、残すべき最後の文字に一致すれば残し、不一致なら未使用の末尾 2 キーを「入力、削除」で消す。残すキー同士の間と最後の後の捨てるキーは偶数個が必要で、偶数個飛ばして最も右の一致を採ればそれ以前に使える場所が減らない。先頭の余りも 2 個ずつ打って消し、奇数なら最初の 1 個だけ空の削除にする。削除 1 回で余分なキーは高々 2 個しか処理できず、この割当は下界 $\lceil(N-M)/2\rceil$ を達成する。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N+M)$、結果以外 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/OptionalBackspaceKeys.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::optional_backspace_keys("abc","a");
    assert(w && *w=="TTB");
}
~~~
