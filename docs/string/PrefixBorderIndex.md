---
title: 接頭辞どうしの共通ボーダーと出現回数
documentation_of: ../../daily/string/PrefixBorderIndex.hpp
---

## 問題

固定列 $S$ の各接頭辞に対して、先頭と末尾の両方に一致する長さ（ボーダー）を扱う。
指定順位のボーダー、2接頭辞に共通する最大ボーダー、接頭辞の $S$ 全体での出現数を求める。

## API

名前空間は `eez::daily`。

- `PrefixBorderIndex(s)`：`size()`、添字アクセス、等値比較ができる列を前処理する。元の列への参照は保持しない。
- `border_count(n)`、`kth_border(n,k)`：長さ $n$ の接頭辞のボーダーの個数と、長さ降順の $k$ 番目（0始まり）。全長と空を含む。長さ0の接頭辞では両者が同じなので、空のボーダー1つだけ。順位または接頭辞長が範囲外なら `std::out_of_range`。
- `common_border(n,m)`：2接頭辞に共通する最大ボーダーの長さ。片方の接頭辞そのものでもよい。
- `proper_border(n)`：全長を除いた最大ボーダー。 $n=0$ なら $0$。 `occurrences(n)`：元の列全体のどの位置にその接頭辞が現れるかを数える。各開始位置を別々に数え、出現同士が重なってもよい。 $n=0$ なら $$\lvert S\rvert+1$$。

~~~cpp
#include "daily/string/PrefixBorderIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    const eez::daily::PrefixBorderIndex idx(std::string_view("ababa"));
    assert(idx.common_border(3, 5) == 3 && idx.kth_border(5, 2) == 1);
    assert(idx.occurrences(1) == 3);
}
~~~

## 計算量

構築は長さ $N$ に対して時間・空間 $O(N\log N)$。 $N\le1$ の場合は定数時間。
順位選択・共通ボーダーは各 $O(\log N)$（$N\le1$ では定数）、個数・真の最大ボーダー・出現数は各 $O(1)$。
