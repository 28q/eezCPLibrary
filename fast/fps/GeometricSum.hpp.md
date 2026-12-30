---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/geometric_sum.cpp
    title: tests/geometric_sum.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-prefix-sum-of-polynomial.test.cpp
    title: verify/verify-yosupo-fps/yosupo-prefix-sum-of-polynomial.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
    title: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial.test.cpp
    title: verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/GeometricSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/GeometricSum.hpp
  bundledCode: "#line 2 \"fast/fps/GeometricSum.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/GeometricSum.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Weighted discrete antiderivatives over an exact field, in sample or\n\
    // coefficient form. A table of m consecutive samples needs m! nonzero.\ntemplate<class\
    \ F>\nclass GeometricSum {\n    using V = std::vector<F>;\n    F ratio_, constant_\
    \ = F(0);\n    V partial_, weight_;\n\n    static F pow(F x,std::uint64_t k) {\n\
    \        F v(1);\n        for (;k;k>>=1,x=x*x) if (k&1) v=v*x;\n        return\
    \ v;\n    }\n    static F integer(std::uint64_t n) {\n        F v(0),b(1);\n \
    \       for (;n;n>>=1,b=b+b) if (n&1) v=v+b;\n        return v;\n    }\n    static\
    \ int size(std::size_t m) {\n        if (!m) throw std::invalid_argument(\"GeometricSum\
    \ samples\");\n        if (m>INT_MAX/2) throw std::length_error(\"GeometricSum\
    \ degree\");\n        return int(m);\n    }\n    static V invfact(int m,F& fact)\
    \ {\n        fact=F(1);\n        for (int i=1;i<=m;++i) fact=fact*F(i);\n    \
    \    if (fact==F(0)) throw std::domain_error(\"GeometricSum characteristic\");\n\
    \        V t(m+1,F(0));\n        t[m]=fact.inv();\n        for (int i=m;i>0;--i)\
    \ t[i-1]=t[i]*F(i);\n        return t;\n    }\n\npublic:\n    // f(0),...,f(m-1),\
    \ deg f < m. The scaled Lagrange table at 0,...,m\n    // interpolates ratio^(m-i)*(S(i)-constant),\
    \ even for zero ratio.\n    GeometricSum(F ratio,const V& samples):ratio_(ratio)\
    \ {\n        int m=size(samples.size());\n        F fact(1),mult(1);\n       \
    \ weight_=invfact(m,fact);\n        for (int i=0;i<=m/2;++i) {\n            F\
    \ w=weight_[i]*weight_[m-i];\n            weight_[i]=w;\n            weight_[m-i]=w;\n\
    \        }\n        partial_.assign(m+1,F(0));\n        for (int i=0;i<m;++i)\
    \ {\n            partial_[i+1]=partial_[i]+mult*samples[i];\n            mult=mult*ratio;\n\
    \        }\n        mult=F(1);\n        F acc(0);\n        for (int i=m;i>=0;--i)\
    \ {\n            F w=mult*weight_[i];\n            acc=acc+w*partial_[i];\n  \
    \          weight_[i]=w;\n            mult=mult*(F(0)-ratio);\n        }\n   \
    \     if (!(ratio==F(1))) constant_=fact*acc*pow(F(1)-ratio,m).inv();\n      \
    \  for (int i=0;i<=m;++i) weight_[i]=weight_[i]*(partial_[i]-constant_);\n   \
    \ }\n\n    // Power samples i^degree by a multiplicative linear sieve. 0^0=1.\n\
    \    static GeometricSum power(F r,int degree) {\n        if (degree<0) throw\
    \ std::invalid_argument(\"GeometricSum negative exponent\");\n        int m=size(std::size_t(degree)+1);\n\
    \        V samples(m,F(1));\n        if (degree) samples[0]=F(0);\n        {\n\
    \            std::vector<int> primes;\n            std::vector<unsigned char>\
    \ composite(m,0);\n            for (int i=2;i<m;++i) {\n                if (!composite[i])\
    \ {\n                    primes.push_back(i);\n                    samples[i]=pow(F(i),degree);\n\
    \                }\n                int top=(m-1)/i;\n                for (int\
    \ p : primes) {\n                    if (p>top) break;\n                    composite[i*p]=1;\n\
    \                    samples[i*p]=samples[i]*samples[p];\n                   \
    \ if (i%p==0) break;\n                }\n            }\n        }\n        return\
    \ GeometricSum(r,samples);\n    }\n\n    // Sum_{0<=i<n} ratio^i f(i). No divisions\
    \ depending on the query,\n    // including when n reduces to one of the sample\
    \ nodes.\n    F prefix(std::uint64_t n) const {\n        if (n<partial_.size())\
    \ return partial_[std::size_t(n)];\n        int m=int(partial_.size())-1;\n  \
    \      F x=integer(n), value(0), product(1);\n        for (int i=0;i<=m;++i) {\n\
    \            F t=x-F(i);\n            value=value*t+product*weight_[i];\n    \
    \        product=product*t;\n        }\n        return constant_+pow(ratio_,n-m)*value;\n\
    \    }\n    // Rational generating function evaluated at ratio (not convergence).\n\
    \    F limit() const {\n        if (ratio_==F(1)) throw std::domain_error(\"GeometricSum\
    \ ratio one\");\n        return constant_;\n    }\n\n    // Ascending coefficients\
    \ of g such that r*g(X+h)-g(X)=f(X).\n    // Return m+1 entries; normalize g(0)=0\
    \ for r=1. The convolution\n    // callback returns the full linear product of\
    \ nonempty vectors.\n    template<class Conv>\n    static V antidifference(F r,F\
    \ h,const V& coeff,Conv conv) {\n        int m=size(coeff.size());\n        bool\
    \ integrate=r==F(1);\n        if (integrate && h==F(0)) throw std::domain_error(\"\
    GeometricSum zero step\");\n        F fact(1);\n        V inv=invfact(m,fact);\n\
    \        V a(m,F(0)),b(m,F(0));\n        F power=integrate ? h : r;\n        fact=F(1);\n\
    \        for (int i=0;i<m;++i) {\n            // a is the symbol of r exp(h D)\
    \ - 1 (divided by D for r=1).\n            a[i]=power*inv[i+int(integrate)];\n\
    \            power=power*h;\n            b[m-1-i]=coeff[i]*fact;\n           \
    \ fact=fact*F(i+1);\n        }\n        if (!integrate) a[0]=a[0]-F(1);\n    \
    \    auto multiply=[&](const V& x,const V& y) {\n            V z=conv(x,y);\n\
    \            if (z.size()!=x.size()+y.size()-1)\n                throw std::invalid_argument(\"\
    GeometricSum convolution length\");\n            return z;\n        };\n     \
    \   V inverse(1,a[0].inv());\n        for (int k=1;k<m;) {\n            int s=std::min(2*k,m);\n\
    \            V error=multiply(V(a.begin(),a.begin()+s),inverse);\n           \
    \ // The first k coefficients of a*inverse are 1,0,...,0.\n            V tail=multiply(V(error.begin()+k,error.begin()+s),inverse);\n\
    \            for (int i=0;i<s-k;++i) inverse.push_back(F(0)-tail[i]);\n      \
    \      k=s;\n        }\n        b=multiply(inverse,b);\n        V answer(m+1,F(0));\n\
    \        for (int i=0;i<m;++i) {\n            int j=i+int(integrate);\n      \
    \      answer[j]=b[m-1-i]*inv[j];\n        }\n        return answer;\n    }\n\
    };\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/GeometricSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/GeometricSum.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// Weighted discrete antiderivatives over an exact field, in sample or\n// coefficient\
    \ form. A table of m consecutive samples needs m! nonzero.\ntemplate<class F>\n\
    class GeometricSum {\n    using V = std::vector<F>;\n    F ratio_, constant_ =\
    \ F(0);\n    V partial_, weight_;\n\n    static F pow(F x,std::uint64_t k) {\n\
    \        F v(1);\n        for (;k;k>>=1,x=x*x) if (k&1) v=v*x;\n        return\
    \ v;\n    }\n    static F integer(std::uint64_t n) {\n        F v(0),b(1);\n \
    \       for (;n;n>>=1,b=b+b) if (n&1) v=v+b;\n        return v;\n    }\n    static\
    \ int size(std::size_t m) {\n        if (!m) throw std::invalid_argument(\"GeometricSum\
    \ samples\");\n        if (m>INT_MAX/2) throw std::length_error(\"GeometricSum\
    \ degree\");\n        return int(m);\n    }\n    static V invfact(int m,F& fact)\
    \ {\n        fact=F(1);\n        for (int i=1;i<=m;++i) fact=fact*F(i);\n    \
    \    if (fact==F(0)) throw std::domain_error(\"GeometricSum characteristic\");\n\
    \        V t(m+1,F(0));\n        t[m]=fact.inv();\n        for (int i=m;i>0;--i)\
    \ t[i-1]=t[i]*F(i);\n        return t;\n    }\n\npublic:\n    // f(0),...,f(m-1),\
    \ deg f < m. The scaled Lagrange table at 0,...,m\n    // interpolates ratio^(m-i)*(S(i)-constant),\
    \ even for zero ratio.\n    GeometricSum(F ratio,const V& samples):ratio_(ratio)\
    \ {\n        int m=size(samples.size());\n        F fact(1),mult(1);\n       \
    \ weight_=invfact(m,fact);\n        for (int i=0;i<=m/2;++i) {\n            F\
    \ w=weight_[i]*weight_[m-i];\n            weight_[i]=w;\n            weight_[m-i]=w;\n\
    \        }\n        partial_.assign(m+1,F(0));\n        for (int i=0;i<m;++i)\
    \ {\n            partial_[i+1]=partial_[i]+mult*samples[i];\n            mult=mult*ratio;\n\
    \        }\n        mult=F(1);\n        F acc(0);\n        for (int i=m;i>=0;--i)\
    \ {\n            F w=mult*weight_[i];\n            acc=acc+w*partial_[i];\n  \
    \          weight_[i]=w;\n            mult=mult*(F(0)-ratio);\n        }\n   \
    \     if (!(ratio==F(1))) constant_=fact*acc*pow(F(1)-ratio,m).inv();\n      \
    \  for (int i=0;i<=m;++i) weight_[i]=weight_[i]*(partial_[i]-constant_);\n   \
    \ }\n\n    // Power samples i^degree by a multiplicative linear sieve. 0^0=1.\n\
    \    static GeometricSum power(F r,int degree) {\n        if (degree<0) throw\
    \ std::invalid_argument(\"GeometricSum negative exponent\");\n        int m=size(std::size_t(degree)+1);\n\
    \        V samples(m,F(1));\n        if (degree) samples[0]=F(0);\n        {\n\
    \            std::vector<int> primes;\n            std::vector<unsigned char>\
    \ composite(m,0);\n            for (int i=2;i<m;++i) {\n                if (!composite[i])\
    \ {\n                    primes.push_back(i);\n                    samples[i]=pow(F(i),degree);\n\
    \                }\n                int top=(m-1)/i;\n                for (int\
    \ p : primes) {\n                    if (p>top) break;\n                    composite[i*p]=1;\n\
    \                    samples[i*p]=samples[i]*samples[p];\n                   \
    \ if (i%p==0) break;\n                }\n            }\n        }\n        return\
    \ GeometricSum(r,samples);\n    }\n\n    // Sum_{0<=i<n} ratio^i f(i). No divisions\
    \ depending on the query,\n    // including when n reduces to one of the sample\
    \ nodes.\n    F prefix(std::uint64_t n) const {\n        if (n<partial_.size())\
    \ return partial_[std::size_t(n)];\n        int m=int(partial_.size())-1;\n  \
    \      F x=integer(n), value(0), product(1);\n        for (int i=0;i<=m;++i) {\n\
    \            F t=x-F(i);\n            value=value*t+product*weight_[i];\n    \
    \        product=product*t;\n        }\n        return constant_+pow(ratio_,n-m)*value;\n\
    \    }\n    // Rational generating function evaluated at ratio (not convergence).\n\
    \    F limit() const {\n        if (ratio_==F(1)) throw std::domain_error(\"GeometricSum\
    \ ratio one\");\n        return constant_;\n    }\n\n    // Ascending coefficients\
    \ of g such that r*g(X+h)-g(X)=f(X).\n    // Return m+1 entries; normalize g(0)=0\
    \ for r=1. The convolution\n    // callback returns the full linear product of\
    \ nonempty vectors.\n    template<class Conv>\n    static V antidifference(F r,F\
    \ h,const V& coeff,Conv conv) {\n        int m=size(coeff.size());\n        bool\
    \ integrate=r==F(1);\n        if (integrate && h==F(0)) throw std::domain_error(\"\
    GeometricSum zero step\");\n        F fact(1);\n        V inv=invfact(m,fact);\n\
    \        V a(m,F(0)),b(m,F(0));\n        F power=integrate ? h : r;\n        fact=F(1);\n\
    \        for (int i=0;i<m;++i) {\n            // a is the symbol of r exp(h D)\
    \ - 1 (divided by D for r=1).\n            a[i]=power*inv[i+int(integrate)];\n\
    \            power=power*h;\n            b[m-1-i]=coeff[i]*fact;\n           \
    \ fact=fact*F(i+1);\n        }\n        if (!integrate) a[0]=a[0]-F(1);\n    \
    \    auto multiply=[&](const V& x,const V& y) {\n            V z=conv(x,y);\n\
    \            if (z.size()!=x.size()+y.size()-1)\n                throw std::invalid_argument(\"\
    GeometricSum convolution length\");\n            return z;\n        };\n     \
    \   V inverse(1,a[0].inv());\n        for (int k=1;k<m;) {\n            int s=std::min(2*k,m);\n\
    \            V error=multiply(V(a.begin(),a.begin()+s),inverse);\n           \
    \ // The first k coefficients of a*inverse are 1,0,...,0.\n            V tail=multiply(V(error.begin()+k,error.begin()+s),inverse);\n\
    \            for (int i=0;i<s-k;++i) inverse.push_back(F(0)-tail[i]);\n      \
    \      k=s;\n        }\n        b=multiply(inverse,b);\n        V answer(m+1,F(0));\n\
    \        for (int i=0;i<m;++i) {\n            int j=i+int(integrate);\n      \
    \      answer[j]=b[m-1-i]*inv[j];\n        }\n        return answer;\n    }\n\
    };\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/GeometricSum.hpp
  requiredBy:
  - tests/geometric_sum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial-limit.test.cpp
  - verify/verify-yosupo-other/yosupo-sum-of-exponential-times-polynomial.test.cpp
  - verify/verify-yosupo-fps/yosupo-prefix-sum-of-polynomial.test.cpp
documentation_of: fast/fps/GeometricSum.hpp
layout: document
title: "\u6307\u6570\u91CD\u307F\u4ED8\u304D\u591A\u9805\u5F0F\u306E\u7D2F\u7A4D\u548C\
  \u30FB\u5DEE\u5206\u65B9\u7A0B\u5F0F"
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

$r\ne1$ で多項式重みの母関数を通分すると、分母は $(1-r)^m$。部分和 $S_i$ について定数項を $C$ とすると、$r\ne0,1$ のとき $r^{m-i}(S_i-C)$ は $i$ の次数 $<m$ の多項式になる。$0,\ldots,m$ での $m$ 次差分を 0 と置いて $C$ を求め、同じ点列の Lagrange 評価を、入力依存の逆元を使わずに積み上げる。$r=1$ の部分和は次数 $\le m$ なので $C=0$ で通常の補間、$r=0$ は幾何因子からそのまま定数和に退化する。任意サンプルの構築 $O(m)$、領域 $O(m)$。 `power` は線形篩と各素数につき $O(\log d)$ の冪計算。既知部分和の取得は $O(1)$、それ以外は $O(m+\log n)$ の体演算。

係数の差分逆演算は微分 $D$ による $r\exp(hD)-1$。$r=1$ なら $D$ を一つ外して逆作用素を計算し、最後に定数項 0 で積分する。階乗でスケールした係数列を逆順にすれば $D$ の作用が添字移動となり、作用素逆元を長さ $m$ の積で適用できる。Newton 倍化では積の最初の $k$ 項がすでに $1,0,\ldots,0$ なので、後半だけで補正を作る。全長積の時間 $M(m)$ が $M(m)/m$ 非減少なら $O(M(m))$、追加領域 $O(m)$＋積コールバックの作業領域。

## 検証・計測

独立 1,000 例で特性・差分・巨大な添字を検証し、F101 の周期直接計算でも `UINT64_MAX` を含む 6,000 件と照合。Library Checker の指数多項式の有限和 20 件・有理評価 10 件・多項式の累積和 26 件をローカル検証した。任意刻み・任意サンプル・両側の退化を全て公式ケースで確かめたわけではない。オンライン提出はない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 回中央値。4,000 係数の差分逆演算 4.06 ms 対三角法 125 ms、30,000 係数では 39–43 ms（再評価で照合）。次数 64・64 ビット添字の 1,200 件は約 1.10 ms。添字 0〜11 を 20 万回問い合わせる既知の小範囲では、汎用約 2.49 ms 対専用の事前表 0.619 ms。大規模公式ケースのピークは約 116 MiB。
