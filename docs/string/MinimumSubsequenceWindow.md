---
title: パターンを部分列として含む最短区間
documentation_of: ../../daily/string/MinimumSubsequenceWindow.hpp
---

## 問題

パターン $P$ とテキスト $S$ に対して、$P$ が部分列として含まれる $S$ の連続区間のうち、最短のものを求める。
同じ長さなら左端が最も小さいものを返す。

## API

- `eez::daily::MinimumSubsequenceWindow(p)`：`std::string_view` のバイト列パターンを前処理する。元のパターンは保持しない。
- `query(s)`：`std::string_view` のテキストに対して、0始まり半開区間を `std::optional<Interval>` で返す。`Interval` は `std::pair<std::size_t,std::size_t>`。存在しなければ `std::nullopt`。空パターンでは $[0,0)$。
- パターン中の相異なる位置でも、同じバイトならそれぞれ別の一致候補として処理する。テキスト内でパターンを構成する位置は連続でなくてよい。一致した各位置は返さず、答えの区間だけを返す。NUL を含む入力は正しい長さを持つビューで渡す。

~~~cpp
#include "daily/string/MinimumSubsequenceWindow.hpp"
#include <cassert>
int main() {
    const eez::daily::MinimumSubsequenceWindow index("bde");
    const auto p = index.query("abcdebdde");
    assert(p && p->first == 1 && p->second == 5);
}
~~~

## 計算量

パターン長 $M$ に対し構築と格納空間 $O(M)$（空なら定数）。
テキスト長 $N$、$S_i=P_j$ となる位置対の総数 $C$ に対して照会時間 $O(N+M+C)$、作業領域 $O(M)$。空パターンまたは $N<M$ の場合は定数時間で返る。
