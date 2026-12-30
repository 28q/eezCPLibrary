---
title: 重ならない最長繰り返し連続部分列
documentation_of: ../../daily/string/NonOverlappingRepeat.hpp
---

## 問題

列 $S$ と非負整数 $G$ に対して、同じ内容の非空な連続部分列が、間を $G$ 要素以上空けて2回現れるもののうち最長のものを求める。

## API

- `longest_nonoverlapping_repeat(index, gap = 0)`：バイト列または整数列の `SuffixIndex` と `int gap` を渡す。負の間隔は `std::invalid_argument`。解がなければ `nullopt`。
- `first,second` は0始まりの開始位置、`length` は長さ。間隔条件は `second - first - length >= gap`。最長解が複数なら索引が設定する記号順序で辞書順最小の内容を選び、その左端と右端の出現を返す。

~~~cpp
#include "daily/string/NonOverlappingRepeat.hpp"
#include <cassert>
int main() {
    const eez::daily::SuffixIndex index("banana");
    const auto r = eez::daily::longest_nonoverlapping_repeat(index);
    assert(r && r->first == 1 && r->second == 3 && r->length == 2);
}
~~~

## 計算量

列の長さ $N$ に対し、既に構築した索引から求める時間は $O(N\log N)$、追加領域は $O(1)$。$N\le1$ の場合は定数時間。

長さを二分探索する。ある長さで隣接 LCP がその長さ以上の接尾辞をまとめ、同じ内容の出現位置の差の最大値を調べる。
