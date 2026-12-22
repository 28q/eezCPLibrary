---
title: 直積格子からの多変数補間と勾配
documentation_of: ../../daily/math/TensorGridInterpolation.hpp
---

## 問題

各軸の標本点と、その直積上の値が与えられる。軸ごとの次数が標本数未満の多項式を補間し、任意点の値と勾配を求める。

## API

`TensorGridInterpolation<F>(nodes,grid), evaluate(point)`

各軸は空でなく、同一軸の相異なる節点同士の差がすべて単元であること。異なる軸間で節点が同じでもよい。
直積上の値は長さ $V$ の配列とし、最後の軸を最速に並べる。たとえば2軸なら格子点 $(i,j)$ の値を `grid[i*n1+j]` に置く。
`evaluate` は値 `value` と軸順の偏微分列 `gradient` を返す。標本点上でも動き、照会時に除算しない。
$$D$$ は軸数、$$n_i$$ は軸 $$i$$ の標本数、$$V=\prod_i n_i$$。
空の軸、値配列の長さ不一致、および照会点の次元不一致は `std::invalid_argument`。
0軸の場合は、空の軸を1本指定するのではなく軸配列自体を空にし、標本値は1個指定する。空の点を照会するとその値と空勾配を返す。

## 計算量

構築 $$O(V+\sum_i n_i^2)$$、照会 $O(DV)$（0軸では定数時間）、領域 $$O(V+\sum_i n_i)$$。各軸の標本数 $n_i$ は $V$ 以下。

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
