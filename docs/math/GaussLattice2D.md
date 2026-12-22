---
title: 二次元整数格子の最短・最近ベクトル
documentation_of: ../../daily/math/GaussLattice2D.hpp
---

## 問題

一次独立な二つの整数ベクトルで生成される格子が与えられる。非零の最短ベクトル、または指定点から最も近い格子点を求める。

## API

`GaussLattice2D<Z>(a,b), shortest_nonzero(), reduced_basis(), closest(point)`

$$Z$$ は符号付きの厳密整数型。内積・行列式・平方距離・基底変換などの中間値が収まる型を選ぶ。
入力・目標点は `LatticeVector2<Z>{x,y}`。`coefficients={s,t}` は元の入力基底 $$a,b$$ に対して $$sa+tb$$ を表す。`shortest_nonzero()` は内部の結果への参照、`reduced_basis()` は基底2本のコピー。
`closest(point)` は格子点と平方距離 `squared_distance` を返す。等距離の解が複数ある場合も一例のみ。
二次元の全格子が対象で、矩形・多角形などの範囲制約は扱わない。一次従属な入力は `std::invalid_argument`。整数幅の不足は検査しない。

## 計算量

構築は Gauss 簡約の各ステップで定数回の整数算術。短縮したベクトルが現在の短い側より短い場合に入れ替えて続ける。最近点照会では簡約基底で高々2本の平行な格子列を確認する。照会の整数算術は定数回で、多倍長型の1演算の費用は別。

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
