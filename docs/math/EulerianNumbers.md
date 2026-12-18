---
title: 下降数ごとの順列数 (Eulerian 数)
documentation_of: ../../daily/math/EulerianNumbers.hpp
---

## 問題

順列の長さ \(n\) が与えられる。隣接する値が減少する位置の個数がちょうど \(k\) の順列を、すべての \(k\) について数える。

## API

`eulerian_numbers<T>(n), eulerian_numbers_fast<F>(n,multiply)`

添字 \(k\) が下降回数。\(n>0\) の場合に \(k=0,\ldots,n-1\)、空順列だけは \([1]\) を返す。
既定の漸化式版は除算を使わない。畳み込み版は \((n+1)!\) が単元となる型と、多項式積関数を使う。
\(M(n)\) は長さ \(n\) 程度の畳み込みにかかる時間。

## 計算量

漸化式版は時間 \(O(n^2)\)、畳み込み版は \(O(n\log n+M(n))\)。追加領域 \(O(n)\) と畳み込みの領域。

## 使用例

~~~cpp
#include "daily/math/EulerianNumbers.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto a=eez::daily::eulerian_numbers<long long>(4);
    assert(a==std::vector<long long>({1,11,11,1}));
}
~~~
