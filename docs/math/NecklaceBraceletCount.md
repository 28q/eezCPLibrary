---
title: 回転・反転を同一視した環状彩色数
documentation_of: //daily/math/NecklaceBraceletCount.hpp
---

## 問題

長さ \(n\) の円環と \(c\) 色が与えられる。回転だけ、または回転と反転を同一視した彩色の個数を求める。

## API

`necklace_bracelet_count(n,colors,divide)`

戻り値 `rotation_orbits` と `dihedral_orbits` はそれぞれ回転、回転と反転の同値類数。
\(n=0\) の結果はいずれも 1。`2*n` が 64 ビット符号なし整数で表せる範囲。
`divide(sum,order)` に Burnside の分母と分子を渡す。整数型では正確な除算を使い、中間積や和をオーバーフローさせない。
剰余演算を使うときは分母が可逆な法を用いるか、位数の倍数を法に含めて必要な情報を保つ。\(\tau(n)\) は約数の個数。

## 計算量

時間 \(O(\sqrt{n}+\tau(n)\log(n+1))\)、領域 \(O(\tau(n))\)

## 使用例

~~~cpp
#include "daily/math/NecklaceBraceletCount.hpp"
#include <cassert>
int main() {
    const auto b=eez::daily::necklace_bracelet_count(6,2ULL,[](auto a,auto d) { return a/d; });
    assert(b.rotation_orbits==14 && b.dihedral_orbits==13);
}
~~~
