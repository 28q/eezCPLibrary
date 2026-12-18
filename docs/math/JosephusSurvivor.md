---
title: ヨセフス問題の最後の生存者
documentation_of: //daily/math/JosephusSurvivor.hpp
---

## 問題

円状に並ぶ \(n\) 人を先頭から数え、\(k\) 人目を除去する操作を繰り返す。最後に残る人の番号を求める。

## API

`josephus_survivor(n,k)`

番号は 0 始まり。最初に \((k-1)\bmod n\) を除去し、次の人から数え直す。
`n` と `k` は正の 64 ビット符号なし整数。
歩幅が 1 なら定数時間。歩幅が人数に近い場合や上回る場合、線形時間になり得る。

## 計算量

時間 \(O(n)\)、小さな k では \(O(k\log(n/k+1)+k)\)。領域は縮約段数に比例。

## 使用例

~~~cpp
#include "daily/math/JosephusSurvivor.hpp"
#include <cassert>
int main() {
    assert(eez::daily::josephus_survivor(7,3)==3);
}
~~~
