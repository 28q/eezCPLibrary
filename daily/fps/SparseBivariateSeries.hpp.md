---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_bivariate_series.cpp
    title: tests/daily_sparse_bivariate_series.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
    title: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/SparseBivariateSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SparseBivariateSeries.hpp
  bundledCode: "#line 2 \"daily/fps/SparseBivariateSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/SparseBivariateSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// A sparse\
    \ operand in F[x,y]/(x^h,y^w). Results are dense, [x^i y^j] at i*w+j.\ntemplate<class\
    \ F> class SparseBivariateSeries {\npublic:\n    using size_type=std::size_t;\n\
    \    using Poly=std::vector<F>;\n    struct Term { size_type x,y; F value; };\n\
    private:\n    size_type h,w;\n    std::vector<Term> tail;\n    F c=F(0);\n   \
    \ enum class Op { divide, log, exp, power };\n\n    static F inverse_of(F x) {\n\
    \        if (x==F(0)) throw std::domain_error(\"sparse bivariate FPS: nonunit\"\
    );\n        const F u=[&] { if constexpr(requires { x.inv(); }) return x.inv();\
    \ else return F(1)/x; }();\n        if (!(u*x==F(1))) throw std::domain_error(\"\
    sparse bivariate FPS: nonunit\");\n        return u;\n    }\n    static F scalar_power(F\
    \ x,std::uint64_t n) {\n        F v(1);\n        while (n) { if (n&1) v=v*x; n>>=1;\
    \ if (n) x=x*x; }\n        return v;\n    }\n    static Poly inverse_indices(size_type\
    \ n) {\n        Poly v(n,F(1));\n        for (size_type i=1;i<n;++i) v[i]=v[i-1]*F(i);\n\
    \        F r=inverse_of(v.back());\n        for (size_type i=n-1;i>0;--i) { v[i]=v[i-1]*r;\
    \ r=r*F(i); }\n        return v;\n    }\n\n    template<Op op> Poly solve(Poly\
    \ a,F alpha,F inv_c) const {\n        if (tail.empty()) {\n            if constexpr(op==Op::divide)\
    \ for (auto& x:a) x=x*inv_c;\n            return a;\n        }\n        Poly inv;\n\
    \        if constexpr(op!=Op::divide) inv=inverse_indices(std::max(h,w));\n  \
    \      for (size_type i=0;i<h;++i) for (size_type j=0;j<w;++j) {\n           \
    \ const size_type idx=i*w+j;\n            if constexpr(op!=Op::divide) if (!idx)\
    \ continue;\n            // Use x*d/dx for i>0; the x=0 row only needs y*d/dy.\n\
    \            const size_type d=i?i:j;\n            F sum(0);\n            for\
    \ (const auto& t:tail) {\n                if (t.x>i) break;\n                if\
    \ (t.y>j) continue;\n                F v=t.value*a[(i-t.x)*w+j-t.y];\n       \
    \         if constexpr(op==Op::divide) sum=sum-v;\n                else {\n  \
    \                  const auto u=i?t.x:t.y;\n                    if constexpr(op==Op::log)\
    \ sum=sum-F(d-u)*v;\n                    if constexpr(op==Op::exp) sum=sum+F(u)*v;\n\
    \                    if constexpr(op==Op::power) sum=sum+(alpha*F(u)-F(d-u))*v;\n\
    \                }\n            }\n            if constexpr(op==Op::divide) a[idx]=(a[idx]+sum)*inv_c;\n\
    \            if constexpr(op==Op::log) a[idx]=a[idx]+sum*inv[d];\n           \
    \ if constexpr(op==Op::exp) a[idx]=sum*inv[d];\n            if constexpr(op==Op::power)\
    \ a[idx]=sum*inv[d]*inv_c;\n        }\n        return a;\n    }\n    Poly constant(F\
    \ value) const {\n        Poly a(h*w,F(0)); if (!a.empty()) a[0]=value; return\
    \ a;\n    }\npublic:\n    SparseBivariateSeries(size_type height,size_type width,std::span<const\
    \ Term> terms)\n        : h(height),w(width),tail(terms.begin(),terms.end()) {\n\
    \        if (w && h>std::numeric_limits<size_type>::max()/w) throw std::length_error(\"\
    sparse bivariate FPS: shape\");\n        for (const auto& t:tail) if (t.x>=h ||\
    \ t.y>=w) throw std::invalid_argument(\"sparse bivariate FPS: term outside shape\"\
    );\n        const auto less=[](const Term& a,const Term& b) { return std::tie(a.x,a.y)<std::tie(b.x,b.y);\
    \ };\n        if (!std::is_sorted(tail.begin(),tail.end(),less)) std::sort(tail.begin(),tail.end(),less);\n\
    \        size_type n=0;\n        for (const auto& t:tail) {\n            if (!t.x\
    \ && !t.y) c=c+t.value;\n            else if (n && t.x==tail[n-1].x && t.y==tail[n-1].y)\
    \ tail[n-1].value=tail[n-1].value+t.value;\n            else tail[n++]=t;\n  \
    \      }\n        tail.resize(n);\n        std::erase_if(tail,[](const Term& t){return\
    \ t.value==F(0);});\n    }\n    // Dense numerator divided by this sparse denominator.\n\
    \    Poly divide(std::span<const F> numerator) const {\n        if (numerator.size()!=h*w)\
    \ throw std::invalid_argument(\"sparse bivariate FPS: numerator shape\");\n  \
    \      if (numerator.empty()) return {};\n        return solve<Op::divide>(Poly(numerator.begin(),numerator.end()),F(0),inverse_of(c));\n\
    \    }\n    Poly inverse() const {\n        if (!h||!w) return {};\n        return\
    \ solve<Op::divide>(constant(F(1)),F(0),inverse_of(c));\n    }\n    Poly log()\
    \ const {\n        if (!h||!w) return {};\n        if (!(c==F(1))) throw std::invalid_argument(\"\
    sparse bivariate FPS: log constant\");\n        Poly r=constant(F(0)); for (const\
    \ auto& t:tail) r[t.x*w+t.y]=t.value;\n        return solve<Op::log>(std::move(r),F(0),F(1));\n\
    \    }\n    Poly exp() const {\n        if (!h||!w) return {};\n        if (!(c==F(0)))\
    \ throw std::invalid_argument(\"sparse bivariate FPS: exp constant\");\n     \
    \   return solve<Op::exp>(constant(F(1)),F(0),F(1));\n    }\n    // Integer power\
    \ on a unit; k=0 also works for nonunits. INT64_MIN is supported.\n    Poly unit_power(std::int64_t\
    \ k) const {\n        if (!h||!w) return {};\n        if (!k) return constant(F(1));\n\
    \        const F u=inverse_of(c);\n        const auto n=k<0?std::uint64_t(-(k+1))+1:std::uint64_t(k);\n\
    \        return solve<Op::power>(constant(scalar_power(k<0?u:c,n)),F(k),u);\n\
    \    }\n    // Select the branch by supplying its constant coefficient. Not a\
    \ general nonunit root test.\n    std::optional<Poly> unit_root(std::uint64_t\
    \ k,F root_constant) const {\n        if (!k) throw std::invalid_argument(\"sparse\
    \ bivariate FPS: zeroth root\");\n        if (!h||!w) return Poly{};\n       \
    \ const F u=inverse_of(c),a=inverse_of(F(k));\n        if (!(scalar_power(root_constant,k)==c))\
    \ return std::nullopt;\n        return solve<Op::power>(constant(root_constant),a,u);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SparseBivariateSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/SparseBivariateSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// A sparse\
    \ operand in F[x,y]/(x^h,y^w). Results are dense, [x^i y^j] at i*w+j.\ntemplate<class\
    \ F> class SparseBivariateSeries {\npublic:\n    using size_type=std::size_t;\n\
    \    using Poly=std::vector<F>;\n    struct Term { size_type x,y; F value; };\n\
    private:\n    size_type h,w;\n    std::vector<Term> tail;\n    F c=F(0);\n   \
    \ enum class Op { divide, log, exp, power };\n\n    static F inverse_of(F x) {\n\
    \        if (x==F(0)) throw std::domain_error(\"sparse bivariate FPS: nonunit\"\
    );\n        const F u=[&] { if constexpr(requires { x.inv(); }) return x.inv();\
    \ else return F(1)/x; }();\n        if (!(u*x==F(1))) throw std::domain_error(\"\
    sparse bivariate FPS: nonunit\");\n        return u;\n    }\n    static F scalar_power(F\
    \ x,std::uint64_t n) {\n        F v(1);\n        while (n) { if (n&1) v=v*x; n>>=1;\
    \ if (n) x=x*x; }\n        return v;\n    }\n    static Poly inverse_indices(size_type\
    \ n) {\n        Poly v(n,F(1));\n        for (size_type i=1;i<n;++i) v[i]=v[i-1]*F(i);\n\
    \        F r=inverse_of(v.back());\n        for (size_type i=n-1;i>0;--i) { v[i]=v[i-1]*r;\
    \ r=r*F(i); }\n        return v;\n    }\n\n    template<Op op> Poly solve(Poly\
    \ a,F alpha,F inv_c) const {\n        if (tail.empty()) {\n            if constexpr(op==Op::divide)\
    \ for (auto& x:a) x=x*inv_c;\n            return a;\n        }\n        Poly inv;\n\
    \        if constexpr(op!=Op::divide) inv=inverse_indices(std::max(h,w));\n  \
    \      for (size_type i=0;i<h;++i) for (size_type j=0;j<w;++j) {\n           \
    \ const size_type idx=i*w+j;\n            if constexpr(op!=Op::divide) if (!idx)\
    \ continue;\n            // Use x*d/dx for i>0; the x=0 row only needs y*d/dy.\n\
    \            const size_type d=i?i:j;\n            F sum(0);\n            for\
    \ (const auto& t:tail) {\n                if (t.x>i) break;\n                if\
    \ (t.y>j) continue;\n                F v=t.value*a[(i-t.x)*w+j-t.y];\n       \
    \         if constexpr(op==Op::divide) sum=sum-v;\n                else {\n  \
    \                  const auto u=i?t.x:t.y;\n                    if constexpr(op==Op::log)\
    \ sum=sum-F(d-u)*v;\n                    if constexpr(op==Op::exp) sum=sum+F(u)*v;\n\
    \                    if constexpr(op==Op::power) sum=sum+(alpha*F(u)-F(d-u))*v;\n\
    \                }\n            }\n            if constexpr(op==Op::divide) a[idx]=(a[idx]+sum)*inv_c;\n\
    \            if constexpr(op==Op::log) a[idx]=a[idx]+sum*inv[d];\n           \
    \ if constexpr(op==Op::exp) a[idx]=sum*inv[d];\n            if constexpr(op==Op::power)\
    \ a[idx]=sum*inv[d]*inv_c;\n        }\n        return a;\n    }\n    Poly constant(F\
    \ value) const {\n        Poly a(h*w,F(0)); if (!a.empty()) a[0]=value; return\
    \ a;\n    }\npublic:\n    SparseBivariateSeries(size_type height,size_type width,std::span<const\
    \ Term> terms)\n        : h(height),w(width),tail(terms.begin(),terms.end()) {\n\
    \        if (w && h>std::numeric_limits<size_type>::max()/w) throw std::length_error(\"\
    sparse bivariate FPS: shape\");\n        for (const auto& t:tail) if (t.x>=h ||\
    \ t.y>=w) throw std::invalid_argument(\"sparse bivariate FPS: term outside shape\"\
    );\n        const auto less=[](const Term& a,const Term& b) { return std::tie(a.x,a.y)<std::tie(b.x,b.y);\
    \ };\n        if (!std::is_sorted(tail.begin(),tail.end(),less)) std::sort(tail.begin(),tail.end(),less);\n\
    \        size_type n=0;\n        for (const auto& t:tail) {\n            if (!t.x\
    \ && !t.y) c=c+t.value;\n            else if (n && t.x==tail[n-1].x && t.y==tail[n-1].y)\
    \ tail[n-1].value=tail[n-1].value+t.value;\n            else tail[n++]=t;\n  \
    \      }\n        tail.resize(n);\n        std::erase_if(tail,[](const Term& t){return\
    \ t.value==F(0);});\n    }\n    // Dense numerator divided by this sparse denominator.\n\
    \    Poly divide(std::span<const F> numerator) const {\n        if (numerator.size()!=h*w)\
    \ throw std::invalid_argument(\"sparse bivariate FPS: numerator shape\");\n  \
    \      if (numerator.empty()) return {};\n        return solve<Op::divide>(Poly(numerator.begin(),numerator.end()),F(0),inverse_of(c));\n\
    \    }\n    Poly inverse() const {\n        if (!h||!w) return {};\n        return\
    \ solve<Op::divide>(constant(F(1)),F(0),inverse_of(c));\n    }\n    Poly log()\
    \ const {\n        if (!h||!w) return {};\n        if (!(c==F(1))) throw std::invalid_argument(\"\
    sparse bivariate FPS: log constant\");\n        Poly r=constant(F(0)); for (const\
    \ auto& t:tail) r[t.x*w+t.y]=t.value;\n        return solve<Op::log>(std::move(r),F(0),F(1));\n\
    \    }\n    Poly exp() const {\n        if (!h||!w) return {};\n        if (!(c==F(0)))\
    \ throw std::invalid_argument(\"sparse bivariate FPS: exp constant\");\n     \
    \   return solve<Op::exp>(constant(F(1)),F(0),F(1));\n    }\n    // Integer power\
    \ on a unit; k=0 also works for nonunits. INT64_MIN is supported.\n    Poly unit_power(std::int64_t\
    \ k) const {\n        if (!h||!w) return {};\n        if (!k) return constant(F(1));\n\
    \        const F u=inverse_of(c);\n        const auto n=k<0?std::uint64_t(-(k+1))+1:std::uint64_t(k);\n\
    \        return solve<Op::power>(constant(scalar_power(k<0?u:c,n)),F(k),u);\n\
    \    }\n    // Select the branch by supplying its constant coefficient. Not a\
    \ general nonunit root test.\n    std::optional<Poly> unit_root(std::uint64_t\
    \ k,F root_constant) const {\n        if (!k) throw std::invalid_argument(\"sparse\
    \ bivariate FPS: zeroth root\");\n        if (!h||!w) return Poly{};\n       \
    \ const F u=inverse_of(c),a=inverse_of(F(k));\n        if (!(scalar_power(root_constant,k)==c))\
    \ return std::nullopt;\n        return solve<Op::power>(constant(root_constant),a,u);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/SparseBivariateSeries.hpp
  requiredBy:
  - tests/daily_sparse_bivariate_series.cpp
  timestamp: '2026-12-21 21:15:33+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
documentation_of: daily/fps/SparseBivariateSeries.hpp
layout: document
title: "\u758E\u306A2\u5909\u6570\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\
  \u30FB\u5BFE\u6570\u30FB\u6307\u6570\u30FB\u5358\u5143\u306E\u51AA\u3068\u6839"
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
