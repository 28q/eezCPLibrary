---
title: 指定個数の点に加算した後の最大区間和を個数別に求める
documentation_of: ../../daily/algorithm/PointBonusSubarraySpectrum.hpp
---

整数列のちょうど $k$ 個の相異なる位置に一定値 $X$ を加算し、その後で一つの連続区間を残す。得られる最大和を全ての $k$ について求める。

## API

`eez::daily::point_bonus_subarray_spectrum(a,x)`

$k=0,\ldots,N$ の順の最大区間和。空区間を残せば零。 $X$ は正・零・負を許す。元の値と $X$ は int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PointBonusSubarraySpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=point_bonus_subarray_spectrum({1,-2,3},2); assert(p.back()==8 && p.front()==3);
}
~~~

## 成立する理由

長さ $L$ ごとに元の区間和の最大値を計算する。ボーナスをできるだけ内側、罰点をできるだけ外側に置けばよいので、採用区間内の加算点数は $X\ge0$ で $\min(k,L)$、負なら $\max(0,k+L-N)$ が最適。

**関連問題：** [CF1644C](https://codeforces.com/contest/1644/problem/C)
