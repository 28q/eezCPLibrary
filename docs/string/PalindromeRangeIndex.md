---
title: 指定区間内の最長回文
documentation_of: ../../daily/string/PalindromeRangeIndex.hpp
---

## 問題

固定列 $S$ と区間 $[l,r)$ が与えられる。
その区間からはみ出さない最長の回文区間を求める。長さが同じ場合は、開始位置が最小のものを選ぶ。

## API

名前空間は `eez::daily`。

- `PalindromeRangeIndex(s)`：固定列の各回文半径を前処理する。`size()` と添字アクセスを備え、要素は `==` で比較する。
- `longest(l,r)`：最長回文の半開区間。`longest_odd(l,r)` / `longest_even(l,r)`：長さの偶奇を指定する。
- 空区間、または指定した偶奇の非空回文がなければ `{l,l}`。$0\le l\le r\le |S|$。

~~~cpp
#include "daily/string/PalindromeRangeIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const eez::daily::PalindromeRangeIndex index("abacdcx"sv);
    assert((index.longest(0, 7) == std::pair{0, 3}));
    assert((index.longest(1, 7) == std::pair{3, 6}));
}
~~~

## 計算量

Manacher の半径と区間最大値を前処理する。
構築時間・領域は $O(N+(N/64)\log(N/64+1))$、問い合わせは $O(\log N)$。
