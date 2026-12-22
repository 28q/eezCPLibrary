---
title: 指定区間内の最長回文
documentation_of: ../../daily/string/PalindromeRangeIndex.hpp
---

## 問題

固定列 $S$ と区間 $[l,r)$ が与えられる。
その区間からはみ出さない最長の回文区間を求める。長さが同じ場合は、開始位置が最小のものを選ぶ。

## API

名前空間は `eez::daily`。

- `PalindromeRangeIndex(s)`：固定列の各回文半径を前処理する。`size()` は `int` 型の列長を返す。構築後に元の列は参照しない。`size()` と添字アクセスを備え、要素は `==` で比較する。
- `longest(l,r)`：最長回文の0始まり半開区間を `std::pair<int,int>` で返す。`longest_odd(l,r)` / `longest_even(l,r)`：長さの偶奇を指定する。
- 空区間、または指定した偶奇の非空回文がなければ `{l,l}`。引数は符号付き `int`、$$0\le l\le r\le \lvert S\rvert$$ が必要で、違反は `std::out_of_range`。列長が `INT_MAX` を超えると `std::length_error`。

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
構築時間・領域は $O(N+(N/64)\log(N/64+1))$、長さ $L=r-l\ge2$ の問い合わせは $O(\log L)$、$L\le1$ は定数時間。半径の実現可能性と、条件を満たす最初の中心をそれぞれ二分探索する。
