---
title: 二次元整数格子の最短・最近ベクトル
documentation_of: ../../daily/math/GaussLattice2D.hpp
---

## 問題

一次独立な二つの整数ベクトルで生成される格子が与えられる。非零の最短ベクトル、または指定点から最も近い格子点を求める。

## API

`GaussLattice2D<Z>(a,b), shortest_nonzero(), reduced_basis(), closest(point)`

\(Z\) は符号付きの厳密整数型。内積・行列式・平方距離・基底変換などの中間値が収まる型を選ぶ。
各結果は元の基底に対する係数とベクトルを持つ。最近点は平方距離も返す。同距離の解は一つだけ。
二次元の全格子が対象で、矩形・多角形などの範囲制約は扱わない。一次従属な入力は例外。

## 計算量

構築は各 Gauss 簡約ステップで定数回、最近点照会も定数回の整数算術。

## 使用例

~~~cpp
#include "daily/math/GaussLattice2D.hpp"
#include <cassert>
#include <vector>
int main() {
    using V=eez::daily::LatticeVector2<long long>;
    const eez::daily::GaussLattice2D<long long> lattice(V{2,0},V{0,3});
    const auto c=lattice.closest({3,5});
    assert(lattice.shortest_nonzero().vector.norm2()==4 && c.squared_distance==2);
}
~~~
