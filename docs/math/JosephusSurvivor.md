---
title: ヨセフス問題の最後の生存者
documentation_of: ../../daily/math/JosephusSurvivor.hpp
---

## 問題

円状に並ぶ \(n\) 人を先頭から数え、\(k\) 人目を除去する操作を繰り返す。最後に残る人の番号を求める。

## API

`josephus_survivor(n,k)`

番号は 0 始まり。最初に \((k-1)\bmod n\) を除去し、次の人から数え直す。
`n` と `k` は正の `uint64_t`。どちらかが0なら `std::invalid_argument`。
歩幅が 1 なら定数時間。歩幅が人数に近い場合や上回る場合、線形時間になり得る。
なお、`n == UINT64_MAX` かつ `k > n/2` の組は、縮約されず線形ループのカウンタが折り返すため扱わない。

## 計算量

時間 $O(n)$。$1<k<n$ では、縮約と残りの線形処理を合わせて $O(k\log(n/k+1)+k)$。
追加領域は縮約した段数に比例し、最初から線形処理を行う場合は $O(1)$。

## 使用例

~~~cpp
#include "daily/math/JosephusSurvivor.hpp"
#include <cassert>
int main() {
    assert(eez::daily::josephus_survivor(7,3)==3);
}
~~~
