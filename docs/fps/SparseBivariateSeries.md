---
title: 疎な2変数形式的冪級数の逆元・対数・指数・単元の冪と根
documentation_of: ../../daily/fps/SparseBivariateSeries.hpp
---

## 問題

疎な係数表 $f(x,y)$ に対して、$x^H=y^W=0$ として積を打ち切り、逆元・対数・指数などの係数を長方形全体で求める。たとえば $1/(1-x-y)$ は、縦・横に進む格子路の本数を一度に返す。

## API

`eez::daily::SparseBivariateSeries<F> f(H,W,terms)`。各項は `Term{x,y,value}` で、指数は範囲内に限る。順不同・重複可。同じ座標の値は加算する。結果は長さ $HW$ の `std::vector<F>` で、$[x^i y^j]$ は `result[i*W+j]`。

- `f.inverse()`, `f.divide(a)`：$1/f$ または $a/f$。分子 `a` は同じ形の密な表。定数項は単元であること。この2演算は添字での除算を使わない。
- `f.log()`, `f.exp()`：対数・指数。定数項はそれぞれ 1、0。
- `f.unit_power(k)`：定数項が単元の級数の符号付き64ビット整数乗。0 乗は非単元でも 1。非単元の非負整数乗には [密な多変数版](https://28q.github.io/eezCPLibrary/daily/fps/MultivariateSeries.hpp.html) の `pow` を使う。
- `f.unit_root(k,c)`：定数項を $c$ に指定した $k$ 乗根を返す。$k>0$、$k$ と $f(0,0)$ は単元であること。$c^k\ne f(0,0)$ なら `std::nullopt`。平方根は `unit_root(2,c)`。定数項 0 の平方根の存在判定ではない。

係数は厳密な可換環の元で、整数からの構築・加減乗算・比較と `.inv()` または除算を備えること。対数・指数・冪・根で非定数項の漸化式を使う場合、1 から $\max(H,W)-1$ までの整数が単元であること。全次数 $H+W-2$ までの可逆性は不要。非単元の逆元は `std::domain_error`。空の表は正の次数の根を含めて空の結果になる。

## 計算量

入力項数を $K$、重複と零係数を除いた非定数項数を $S$ とする。構築は整列済みなら $O(K)$、それ以外は $O(K\log K)$。$S>0$ では各演算が $O(HWS)$ 時間。$S=0$ でも出力する $HW$ 項の初期化に時間がかかる。空の表は定数。スカラー累乗を使う場合は指数のビット数に比例する時間が加わる。保持領域は $O(K)$、結果を含む演算時の追加領域は $O(HW)$。

$i>0$ では $D=x\partial/\partial x$、$i=0$ の行では $D=y\partial/\partial y$ とする。例えば $g=f^k$ は $fDg=kgDf$ を満たし、現在の係数以外は前の行または同じ行の左側から求まる。疎な $f$ の非零項だけを列挙するので、2次元の密な積は不要。

[Library Checker の2変数FPS提案 #1145](https://github.com/yosupo06/library-checker-problems/issues/1145) に対応する演算を含む。公式問題は [2変数逆元](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d)。その他の演算は小さな長方形での直接計算と照合した。

## 使用例

~~~cpp
#include "daily/fps/SparseBivariateSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ntt998::mint;
    using S=eez::daily::SparseBivariateSeries<F>;
    std::vector<S::Term> terms{ {0,0,1}, {1,0,-1}, {0,1,-1} };
    S f(4,5,terms);
    assert(f.inverse()[3*5+4]==35);
    auto r=f.unit_root(2,F(1)); // 定数項 1 の平方根
    assert(r && 2*(*r)[1]==-F(1));
}
~~~
