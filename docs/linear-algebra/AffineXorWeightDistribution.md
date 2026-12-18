---
title: アフィン XOR 空間のハミング重み分布
documentation_of: ../../daily/linear-algebra/AffineXorWeightDistribution.hpp
---

## 問題

固定ビット幅の生成元列とオフセットに対して、任意の生成元の XOR に
オフセットを加えて得られる異なるビット列を、1 の個数ごとに数える。
同じビット列を得る生成元の選び方が複数あっても、一回だけ数える。

## API

`affine_xor_weight_distribution(width, generators, offset=0, max_enumeration_bits=22)`:
ビット幅は 0〜64。生成元とオフセットは uint64_t で、上位の範囲外ビットはゼロであること。幅0では、すべて0なら空ビット列の重み0を1個数え、結果は `{1}`。
結果の添字 \\(k\\) は重み \\(k\\) の厳密な個数で、結果は幅 + 1 要素。
全空間では総数が \\(2^{64}\\) になるが、個々の重みの個数は uint64_t に収まる。

階数を \\(r\\)、余次元を \\(c\\) として、\\(\min(r,c)\\) が予算を超えると `std::length_error`。予算は列挙したベクトル数ではなく、列挙側の空間の次元。予算0でも階数0または余次元0なら実行できる。
不正な幅や上位ビットがあれば std::invalid_argument。

## 計算量

幅 \\(W\\)、生成元数 \\(N\\)、\\(s=\min(r,c)\\) に対して、
時間 \\(O(NW+W^2+2^s)\\)、補助空間 \\(O(W+1)\\)。
階数が小さければ独立な基底の XOR を Gray 符号順に列挙する。
余次元が小さければ直交補空間 \\(C^\perp\\) を列挙し、アフィンオフセット \\(v\\) の符号を用いて
MacWilliams の公式

\\[
\sum_{x\in v+C} z^{|x|}
=2^{-c}\sum_{u\in C^\perp}(-1)^{u\cdot v}(1-z)^{|u|}(1+z)^{W-|u|}
\\]

の各係数を求める。符号付き中間和は標準の uint64_t 2 語で計算する。
この方法は高階数かつ高余次元の一般の場合を高速にするものではない。

## 使用例

~~~cpp
#include "daily/linear-algebra/AffineXorWeightDistribution.hpp"
#include <cassert>
int main() {
    const std::uint64_t g[]={3,5,6};
    const auto even=eez::daily::affine_xor_weight_distribution(3,g);
    assert((even==std::vector<std::uint64_t>{1,0,3,0}));
}
~~~
