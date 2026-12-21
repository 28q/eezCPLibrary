---
title: 多変数 FPS の長方形打ち切り積・逆元・対数・指数・整数冪
documentation_of: ../../daily/fps/MultivariateSeries.hpp
---

## 問題

変数ごとに打ち切り次数が異なる母関数を、各変数の指数が上限未満の範囲で計算する。
たとえば重さと個数の 2 条件で係数を管理できる。

## API

`eez::daily::fps998::MultivariateSeries box(shape)`。係数は法 998244353 の `Series`。
各辺 $d_i$ は正で、法は各変数の $x_i^{d_i}$。最後の変数の添字を最速で動かして一次元に並べる。
`{h,w}` なら $x^i y^j$ の係数は i*w+j。空の shape はスカラー 1 個。

- `box.size()` は必要な係数数。各入力はこの長さにそろえる。
- `box.mul(f,g)` は範囲外の項を除いた積。
- `box.inv(f), box.log(f), box.exp(f)` は定数項がそれぞれ非零、1、0 のときの逆元、対数、指数。
- `box.pow(f,k)` は非負の 64 ビット整数乗。定数項 0 でもよく、0 乗は 1。

- `box.unit_root(f,k,c)` は定数項が単元の $f$ に対し、定数項が指定値 $c$ である $k$ 乗根を返す。$k>0$ かつ法の倍数でないこと。$c^k$ が $f$ の定数項と一致しない場合は `std::nullopt`。
- `box.unit_sqrt(f)` は定数項の根を自動で一つ選ぶ平方根。定数項が非平方剰余なら `std::nullopt`、0 なら `std::domain_error`。定数項 0 の根の存在判定ではない。

## 計算量

$P=\\prod_i(2d_i-1)$、$D=1+\\sum_i(d_i-1)$ とする。桁上がりを防ぐため各軸を広げるので、**P が $2^{23}$ 以下**であること。変数が多い場合は入力長より P が大幅に大きくなる。
積は $O(P\\log P)$ 時間。逆元・対数・指数は全次数の精度を倍化し、$O(P\\log P\\log(D+1))$ 時間。
整数冪は $O(P\\log P\\log(k+2))$ 時間。各演算の追加領域は $O(P)$。

単元の根は $f$ を定数項で正規化してから対数・指数を各 1 回計算する。分岐の定数項の検証に $O(\log k)$ のスカラー演算が加わる。

## 使用例

~~~cpp
#include "daily/fps/MultivariateSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    MultivariateSeries box({2,3});
    Series f{0,1,0,1,0,0};
    assert(box.pow(f,2)==Series({0,0,1,0,2,0}));
    assert(box.log(box.exp(f))==f);
}
~~~
