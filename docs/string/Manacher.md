---
title: 各中心の最長回文（Manacher）
documentation_of: ../../daily/string/Manacher.hpp
---

## 問題

列 $S$ に対して、各要素または要素間を中心とする最長の回文区間を求める。
得られた半径から、任意の区間 $[l,r)$ が回文か判定する。

## API

名前空間は `eez::daily`。

- `Manacher(s)`：`size()` と添字アクセスを備える列を、要素の `==` で比較して前処理する。元の列は保持しない。
- `odd()[i] = k`：位置 $i$ を中心とする最長回文は $[i-k+1,i+k)$。$k$ は中心を含む半径。
- `even()[i] = k`：位置 $i$ の直前を中心とする最長回文は $[i-k,i+k)$。末尾の直後を中心とする長さ $0$ の区間は格納しない。
- `is_palindrome(l, r)`：$0\le l\le r\le |S|$ に対して、$[l,r)$ が回文なら真。空区間は回文とする。
- `longest()`：最長回文の両端 `{l,r}` を返す。長さが同じなら最左、空列では `{0,0}`。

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

構築は時間・空間 $O(|S|)$。半径配列の参照と区間判定は $O(1)$、最長区間の取得は $O(|S|)$。

## 検証

[Library Checker: Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes)
