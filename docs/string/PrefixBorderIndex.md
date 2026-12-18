---
title: 接頭辞どうしの共通ボーダーと出現回数
documentation_of: ../../daily/string/PrefixBorderIndex.hpp
---

## 問題

固定列 $S$ の各接頭辞に対して、先頭と末尾の両方に一致する長さ（ボーダー）を扱う。
指定順位のボーダー、2接頭辞に共通する最大ボーダー、接頭辞の $S$ 全体での出現数を求める。

## API

名前空間は `eez::daily`。

- `PrefixBorderIndex(s)`：添字アクセスと等値比較ができる列を前処理する。
- `border_count(n)`、`kth_border(n,k)`：長さ $n$ の接頭辞のボーダーの個数と、長さ降順の $k$ 番目（0始まり）。全長と空を含む。
- `common_border(n,m)`：2接頭辞に共通する最大ボーダーの長さ。片方の接頭辞そのものでもよい。
- `proper_border(n)`：全長を除いた最大ボーダー。 $n=0$ なら $0$。 `occurrences(n)`：重複や重なりを含めた出現数。 $n=0$ なら $|S|+1$。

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

構築は長さ $N$ に対して時間・空間 $O(N\log(N+1))$。
順位選択・共通ボーダーは各 $O(\log(N+1))$、個数・真の最大ボーダー・出現数は各 $O(1)$。
