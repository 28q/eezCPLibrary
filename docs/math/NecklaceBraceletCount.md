---
title: 回転・反転を同一視した環状彩色数
documentation_of: ../../daily/math/NecklaceBraceletCount.hpp
---

## 問題

長さ \(n\) の円環と \(c\) 色が与えられる。回転だけ、または回転と反転を同一視した彩色の個数を求める。

## API

`necklace_bracelet_count(n,colors,divide)`

戻り値 `rotation_orbits` と `dihedral_orbits` はそれぞれ回転、回転と反転の同値類数。
$n$ は `uint64_t`。$n=0$ の結果はいずれも1で、`divide` は呼ばない。$2n$ が `uint64_t` に収まらなければ `std::length_error`。
`divide(sum,order)` には、順に Burnside の**分子・分母**を渡す。分母は回転で $n$、回転・反転で $2n$。整数型では正確な除算を使い、中間積や和をオーバーフローさせない。
法 $m$ で分母が可逆なら逆元を掛ける。可逆でない場合、法 $m$ の剰余だけから商は一般には求まらない。
たとえば分子を $2nm$ を法として保持すれば、その非負剰余を分母で整数除算した値から最終結果を法 $m$ で求められる。\(\tau(n)\) は約数の個数。

## 計算量

$n\ge2$ で時間 $O(\sqrt n+\tau(n)\log n)$、領域 $O(\tau(n))$。$n=1$ は定数。

## 使用例

~~~cpp
#include "daily/math/NecklaceBraceletCount.hpp"
#include <cassert>
int main() {
    const auto b=eez::daily::necklace_bracelet_count(6,2ULL,[](auto a,auto d) { return a/d; });
    assert(b.rotation_orbits==14 && b.dihedral_orbits==13);
}
~~~
