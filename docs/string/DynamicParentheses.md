---
title: 更新できる括弧列の区間判定と対応位置
documentation_of: ../../daily/string/DynamicParentheses.hpp
---

## 問題

1文字ずつ更新される丸括弧列に対して、指定区間の対応しない開閉括弧の数、その区間で最初に対応しない閉じ括弧の位置、列全体での指定括弧の相手を求める。

## API

- `eez::daily::DynamicParentheses(s)`：丸括弧列から構築する。`size()` は長さ。`get(i)`、`set(i,c)`、`flip(i)` は取得・置換・反転で、添字は0始まり。構築・置換で丸括弧以外を与えると `invalid_argument`。
- `query(l,r)`：半開区間 $[l,r)$ だけを独立して処理したときの `unmatched_open`（対応しない開き括弧）と `unmatched_close`（対応しない閉じ括弧）。 `balanced()` で両方が0か判定する。空区間は正しい括弧列。
- `first_unmatched_close(l,r)`：区間内だけで対応付けた場合に最初に残る閉じ括弧の位置。`match(i)` は列全体で対応付けた相手の位置。どちらも該当がなければ `nullopt`。
- 不正な添字・区間には `out_of_range`。

~~~cpp
#include "daily/string/DynamicParentheses.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicParentheses s("(()())");
    assert(s.match(0) == 5 && s.query(1, 5).balanced());
    s.flip(0);
    assert(s.first_unmatched_close(0, 6) == 0);
}
~~~

## 計算量

長さ $N$ に対して構築時間・空間 $O(N)$。空列は定数時間・空間。
1文字の取得は $O(1)$、更新・区間照会・対応しない閉じ括弧と相手の探索は $N\ge2$ なら $O(\log N)$、$N\le1$ は定数時間。
