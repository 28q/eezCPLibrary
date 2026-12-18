---
title: 更新できる括弧列の区間判定と対応位置
documentation_of: ../../daily/string/DynamicParentheses.hpp
---

## 問題

丸括弧列に1文字の更新を行いながら、区間が正しい括弧列か、対応しない括弧がいくつあるか、指定位置の相手がどこにあるかを求める。

## API

- `eez::daily::DynamicParentheses(s)`：全体を構築する。 `get(i)`、`set(i,c)`、`flip(i)`：取得・置換・反転。
- `query(l,r)`：半開区間だけを独立して処理したときの `unmatched_open`（対応しない開き括弧）と `unmatched_close`（対応しない閉じ括弧）。 `balanced()` で両方が0か判定する。
- `first_unmatched_close(l,r)`：区間内で初めて残る閉じ括弧の位置。 `match(i)`：全体を左から対応付けたときの相手の位置。存在しなければ `nullopt`。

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

長さ $N$ に対して構築時間・空間 $O(N+1)$。
1文字の取得は $O(1)$、更新・区間照会・相手探索は $O(\log(N+1))$。
