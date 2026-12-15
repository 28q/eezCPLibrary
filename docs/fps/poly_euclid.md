---
title: 多項式の高速除算・拡張 gcd・有理復元
documentation_of: ../../fast/fps/PolyEuclid.hpp
---

正確な体上の多項式を half-GCD で処理する。係数は低次から、空列は零。入力末尾の零は無視し、出力は末尾の零を除いた形。

## API

`eez::fast::PolyEuclid<F,Conv> pe(conv)`。 `Poly = std::vector<F>`。 `F` は 0・1、加減乗算、比較、非零元の `.inv()` を持つ正確な体。 `Conv` は const 呼び出しで **通常の全長線形畳み込み**を返す（非空の長さ $a,b$ に対し $a+b-1$ 要素、末尾の零も残す）。循環積や切り詰め積は不可。小積ではコールバックを呼ばず直接計算する。内部積が大きくなるので、コールバック自身の長さ上限にも注意。

| メソッド | 結果 |
| --- | --- |
| `divide(a,b)` | $a=bq+r$ かつ $\deg r<\deg b$ の `{q,r}` |
| `extended(a,b)` | `Bezout{gcd,x,y}`：モニックな gcd と $ax+by=\mathrm{gcd}$。両方が零なら 3 要素とも空 |
| `inverse(a,m)` | $a^{-1}\bmod m$ があれば最小次数の代表、なければ `nullopt`。非零定数法なら空多項式 |
| `reconstruct(a,m,u,v)` | $aQ\equiv P\pmod m$、$\deg P\le u,\deg Q\le v$、$Q$ モニック、$\gcd(P,Q)=\gcd(Q,m)=1$ の `{P,Q}`。なければ `nullopt` |

有理復元では $u,v\ge0$ かつ $u+v<\deg m$ が必要。零除数、零法、範囲違反、不正な畳み込みの長さは `std::invalid_argument`、入力の係数数が `INT_MAX/16` を超えると `std::length_error`。合成数の剰余環や近似浮動小数点には使えない。

```cpp
#include "fast/fps/PolyEuclid.hpp"
#include <cassert>
#include <vector>

struct Bit {
    int v;
    Bit(int n) : v(n & 1) {}
    Bit operator+(Bit b) const { return v ^ b.v; }
    Bit operator-(Bit b) const { return *this+b; }
    Bit operator*(Bit b) const { return v & b.v; }
    bool operator==(Bit b) const { return v == b.v; }
    Bit inv() const { assert(v); return *this; }
};

int main() {
    using P=std::vector<Bit>;
    const auto conv=[](const P& a,const P& b) {
        P c(a.size()+b.size()-1,0);
        for(std::size_t i=0;i<a.size();++i)
            for(std::size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    eez::fast::PolyEuclid<Bit,decltype(conv)> e(conv);
    auto z=e.inverse({1,1}, {0,0,0,1});
    assert((z == P{1,1,1}));
    auto f=e.reconstruct({1,1,1}, {0,0,0,1}, 0, 1);
    assert((f && f->first == P{1} && f->second == P{1,1}));
}
```

## 原理と計算量

除算の商は、最高次側を反転して級数逆元の Newton 倍化から得る。拡張 gcd では Euclid の各段を 2×2 多項式行列にし、次の余りの次数が目標を下回るまでの段をまとめる。

具体的に上の次数を $n=\deg u$、目標次数を任意に $h\in[0,n]$ とする。次数 $h$ 以上の除数を使う連続段で、商の次数和は次数降下を足した $n-h$ 以下。従って変換行列の行次数も高々 $n-h$。入力の次数 $2h-n$ 未満を捨てても、各商を決める係数に及ぶ誤差は次数 $h$ 未満。高位部分だけで最初の半分の行列を求め、全入力に適用する。その境界で 1 段進め、残りの半分を再帰して合成する。

復元では $a\bmod m$ から出発し、分子次数の上限で止まる余りと $a$ の Bézout 係数を候補にする。最後の除数の次数は $u+1$ 以上。そのため、停止した余りに対応する $a$ の係数の次数は $\deg m-(u+1)$ 以下（最後の余りが零でも、連続する商の次数和で同じ上界が成り立つ）。正しい候補があれば、これと $u+v<\deg m$ から交差差の次数は $\deg m$ 未満で、合同式から零なので同じ比を表す。任意の 2 解の交差差 $P_1Q_2-P_2Q_1$ は $m$ の倍数で次数が $\deg m$ 未満、従って零なので、既約かつモニックなら一意。候補の共通因子を取り除いた後にも合同式を再検査する。この時点で分母と法に共通因子があれば分子も割られ、既約性に反する。

長さ $n$ の畳み込み時間 $M(n)$ に対し、（$M(n)/n$ が非減少なら）除算は $O(M(n))$、拡張 gcd・逆元・復元は $O(M(n)\log(n+1))$。作業領域は $O(n)$＋コールバックの作業領域。NTT 利用時の代表例はそれぞれ $O(n\log n)$ と $O(n\log^2n)$。

## 検証・計測

Library Checker の Division of Polynomials 35 件、Inv of Polynomials 18 件をローカルで照合。この 2 問は通常の除算・逆元のみを検証する。Bézout 恒等式、モニック gcd、有理復元は独立な直接計算と照合。オンライン提出はない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、法 998244353、3 シード中央値。密な次数 8,192 の拡張 gcd は約 0.172 s、二次の直接 Euclid は 0.695 s。次数 50,000 は約 1.40 s、ピーク約 7.1 MiB（恒等式照合を含む）、直接法は計測していない。次数 12 の 3,000 組では 14.2 ms 対 15.4 ms と近く、次数 8,000 と一次式の 10 組は 2.70 ms 対 1.94 ms で直接法が速い。法 $x^{2048}$ に対する構成済みの 6 復元は約 0.158 s。
