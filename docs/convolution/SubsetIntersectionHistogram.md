---
title: 集合対の共通部分または和集合サイズの分布
documentation_of: ../../daily/convolution/SubsetIntersectionHistogram.hpp
---

## 問題

すべての部分集合に対する二つの重み列が与えられる。共通部分または和集合のサイズごとに、集合対の重み積を足し合わせる。

## API

`subset_intersection_histogram(a,b[,by_union])`

ビット幅 \(d\) に対し双方の係数列の長さは \(2^d\)。項の積は必ず `a[A]*b[B]` の順。
真を渡すと和集合、既定は共通部分。添字が求めるサイズで、返る長さは \(d+1\)。両入力が空なら空。
環の加減乗算だけを使う。個々のマスクの AND/OR 畳み込みが必要なら、サイズだけを返す本 API は使えない。

## 計算量

時間 \(O(d2^d+d^2)\)、領域 \(O(2^d)\)。

## 使用例

~~~cpp
#include "daily/convolution/SubsetIntersectionHistogram.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<long long> a(4,1);
    const auto h=eez::daily::subset_intersection_histogram(a,a);
    assert(h==std::vector<long long>({9,6,1}));
}
~~~
