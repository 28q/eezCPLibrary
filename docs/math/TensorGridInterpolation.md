---
title: 直積格子からの多変数補間と勾配
documentation_of: ../../daily/math/TensorGridInterpolation.hpp
---

## 問題

各軸の標本点と、その直積上の値が与えられる。軸ごとの次数が標本数未満の多項式を補間し、任意点の値と勾配を求める。

## API

`TensorGridInterpolation<F>(nodes,grid), evaluate(point)`

軸内の点は相異なり、差が単元であることを想定する。値の添字は最後の軸を最速にして並べる。
`evaluate` は値 `value` と軸順の偏微分列 `gradient` を返す。標本点上でも動き、照会時に除算しない。
\(D\) は軸数、\(n_i\) は軸 \(i\) の標本数、\(V=\prod_i n_i\)。
0 軸なら標本値を一つだけ指定する。照会は値表全体を読む。

## 計算量

構築 \(O(V+\sum_i n_i^2)\)、照会 \(O(DV+\sum_i n_i)\)、領域 \(O(V+\sum_i n_i)\)。

## 使用例

~~~cpp
#include "daily/math/TensorGridInterpolation.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::TensorGridInterpolation<F> t({ {0,1}, {0,2} },{1,7,3,9});
    const std::vector<F> point{4,5};
    const auto got=t.evaluate(point);
    assert(got.value==F(24) && got.gradient==std::vector<F>({2,3}));
}
~~~
