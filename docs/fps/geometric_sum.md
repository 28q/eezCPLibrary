---
title: 指数多項式の和と差分逆演算
documentation_of: ../../fast/fps/GeometricSum.hpp
---

多項式を等間隔の値から表し、巨大な添字までの指数重み付き累積和を求める。係数で与えた多項式からは任意刻みの多項式差分方程式を解ける。

## API

`eez::fast::GeometricSum<F> p(r,samples)` は次数 $<m$ の多項式 $f$ の値 $f(0),\ldots,f(m-1)$ を受け取る。正確な体で 0,1、加減乗算、等値比較、非零元の `.inv()` が必要。 $m!$ は可逆（有限体の標数は $m$ より大きい）。空入力や負の指数は `std::invalid_argument`、内部寸法超過は `std::length_error`、標数条件違反は `std::domain_error`。

- `static power(r,d)` は $f(i)=i^d$ の計画を作る（$0^0=1$）。
- `prefix(std::uint64_t n)` は $\sum_{0\le i<n}r^i f(i)$。空和は 0。$r=0$ の場合は $n>0$ なら $f(0)$。添字は `UINT64_MAX` まで。
- `limit()` は $r\ne1$ における母関数の**有理関数としての評価値**。有限体の解析的な極限・収束ではない。$r=1$ は `std::domain_error`。
- `static antidifference(r,h,coeff,conv)` は $r g(x+h)-g(x)=f(x)$ を満たす係数（低次順）を末尾零も含めて $m+1$ 個返す。$r=1$ は $g(0)=0$ で正規化し、$h=0$ は `std::domain_error`。$r\ne1$ なら次数 $<m$ の解が一意、$h=0$ でも可。$r=0$ では $g=-f$。 `conv` は非空入力の**全長線形畳み込み**を返す。不正な出力長は `std::invalid_argument`。

```cpp
#include "fast/fps/GeometricSum.hpp"
#include <cassert>
struct F {
    int x;
    F(int a) : x((a%7+7)%7) {}
    F operator+(F y) const { return x+y.x; }
    F operator-(F y) const { return x-y.x; }
    F operator*(F y) const { return x*y.x; }
    bool operator==(F y) const { return x==y.x; }
    F inv() const {
        for(int i=1;i<7;++i)if(x*i%7==1)return i;
        assert(false);return 0;
    }
};
int main(){
    auto p=eez::fast::GeometricSum<F>::power(2,1);
    assert(p.prefix(4)==F(0+2+8+24));
}
```

## 原理

$r\ne1$ で多項式重みの母関数を通分すると、分母は $(1-r)^m$。部分和 $S_i$ について定数項を $C$ とすると、$r\ne0,1$ のとき $r^{m-i}(S_i-C)$ は $i$ の次数 $<m$ の多項式になる。$0,\ldots,m$ での $m$ 次差分を 0 と置いて $C$ を求め、同じ点列の Lagrange 評価を、入力依存の逆元を使わずに積み上げる。$r=1$ の部分和は次数 $\le m$ なので $C=0$ で通常の補間、$r=0$ は幾何因子からそのまま定数和に退化する。任意サンプルの構築 $O(m+\log(m+1))$、領域 $O(m)$。 `power` は線形篩と各素数につき $O(\log(d+1))$ の冪計算。既知部分和の取得は $O(1)$、それ以外は $O(m+\log(n+1))$ の体演算。

係数の差分逆演算は微分 $D$ による $r\exp(hD)-1$。$r=1$ なら $D$ を一つ外して逆作用素を計算し、最後に定数項 0 で積分する。階乗でスケールした係数列を逆順にすれば $D$ の作用が添字移動となり、作用素逆元を長さ $m$ の積で適用できる。Newton 倍化では積の最初の $k$ 項がすでに $1,0,\ldots,0$ なので、後半だけで補正を作る。全長積の時間 $M(m)$ が $M(m)/m$ 非減少なら $O(M(m))$、追加領域 $O(m)$＋積コールバックの作業領域。

## 検証・計測

独立 1,000 例で特性・差分・巨大な添字を検証し、F101 の周期直接計算でも `UINT64_MAX` を含む 6,000 件と照合。Library Checker の指数多項式の有限和 20 件・有理評価 10 件・多項式の累積和 26 件をローカル検証した。任意刻み・任意サンプル・両側の退化を全て公式ケースで確かめたわけではない。オンライン提出はない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 回中央値。4,000 係数の差分逆演算 4.06 ms 対三角法 125 ms、30,000 係数では 39–43 ms（再評価で照合）。次数 64・64 ビット添字の 1,200 件は約 1.10 ms。添字 0〜11 を 20 万回問い合わせる既知の小範囲では、汎用約 2.49 ms 対専用の事前表 0.619 ms。大規模公式ケースのピークは約 116 MiB。
