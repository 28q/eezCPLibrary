---
title: ヨセフス問題（円環上の k 番目除去後の最後の添字）
documentation_of: ../../daily/math/JosephusSurvivor.hpp
---

## 問題

円環上に並ぶ $n$ 個の要素から、現在位置を含め $k$ 番目の要素を削除する操作を繰り返す。最後に残る要素の元の添字を求める。

## API

`josephus_survivor(n,k)`

番号は 0 始まり。最初に $$(k-1)\bmod n$$ を除去し、次の人から数え直す。
`n` と `k` は正の `uint64_t`。どちらかが0なら `std::invalid_argument`。
歩幅が 1 なら定数時間。歩幅が人数に近い場合や上回る場合、線形時間になり得る。
なお、`n == UINT64_MAX` かつ `k > n/2` の組は、縮約されず線形ループのカウンタが折り返すため扱わない。

## 計算量

時間 $O(n)$。$1<k<n$ では、縮約と残りの線形処理を合わせて $O(k\log(1+n/k))$。
追加領域は縮約した段数に比例し、最初から線形処理を行う場合は $O(1)$。

## 使用例

~~~cpp
#include "daily/math/JosephusSurvivor.hpp"
#include <cassert>
int main() {
    assert(eez::daily::josephus_survivor(7,3)==3);
}
~~~
