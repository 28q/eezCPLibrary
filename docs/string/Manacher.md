---
title: 各中心の最長回文（Manacher）
documentation_of: ../../daily/string/Manacher.hpp
---

## 問題

列に対して、各要素および要素間を中心とする最長回文の半径を求める。半径を使って指定区間が回文か判定する。

## API

名前空間は `eez::daily`。

- `Manacher(s)`：`size()` と添字アクセスを備える列を、要素の `==` で比較して前処理する。元の列は保持しない。
- `odd()[i] = k`：位置 $i$ を中心とする最長回文は $[i-k+1,i+k)$。$k$ は中心を含む半径。
- `even()[i] = k`：位置 $i$ の直前を中心とする最長回文は $[i-k,i+k)$。末尾の直後を中心とする長さ $0$ の区間は格納しない。
- `is_palindrome(l, r)`：$$0\le l\le r\le \lvert S\rvert$$ に対して、$$[l,r)$$ が回文なら真。空区間は回文とする。添字の範囲はデバッグ時の `assert` で検査するが、範囲外の例外や戻り値は保証しない。
- `longest()`：最長回文を表す0始まり半開区間の両端 `{l,r}` を返す。同長なら最左、空列では `{0,0}`。

~~~cpp
#include "daily/string/Manacher.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    eez::daily::Manacher m("abbae"sv);
    assert(m.odd()[2] == 1 && m.even()[2] == 2);
    assert(m.is_palindrome(0, 4) && !m.is_palindrome(1, 4));
    auto [l, r] = m.longest();
    assert(l == 0 && r == 4);
}
~~~

## 計算量

非空の入力で、要素比較が定数時間なら構築は時間・空間 $$O(\lvert S\rvert)$$。半径配列の参照と区間判定は $$O(1)$$。
`longest()` は半径を毎回走査するため $$O(\lvert S\rvert)$$。空入力での構築と最長区間の取得は定数時間。

## 検証

[Library Checker: Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes)
