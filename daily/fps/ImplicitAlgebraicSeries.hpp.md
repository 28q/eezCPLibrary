---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_formal_and_tensor.cpp
    title: tests/daily_formal_and_tensor.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/ImplicitAlgebraicSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ImplicitAlgebraicSeries.hpp
  bundledCode: "#line 2 \"daily/fps/ImplicitAlgebraicSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ImplicitAlgebraicSeries.hpp.html\n\
    #line 2 \"daily/fps/FormalPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/FormalPowerSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Convolution accepts two spans and returns their\
    \ ordinary product.\ntemplate<class F,class Convolution>\nclass FormalPowerSeries\
    \ {\npublic:\n    using Poly=std::vector<F>;\nprivate:\n    Convolution conv_;\n\
    \    static std::size_t grow(std::size_t m,std::size_t n) { return m+std::min(m,n-m);\
    \ }\n\n    static F inv_unit(F a) {\n        if(a==F{0}) throw std::domain_error(\"\
    zero FPS denominator\");\n        const F inv=[&] {\n            if constexpr(requires\
    \ { a.inv(); }) return a.inv();\n            else return F{1}/a;\n        }();\n\
    \        if(!(a*inv==F{1})) throw std::domain_error(\"FPS denominator is not a\
    \ unit\");\n        return inv;\n    }\n\n    static F scalar_power(F a,std::uint64_t\
    \ k) {\n        F r{1};\n        while(k) {\n            if(k&1) r=r*a;\n    \
    \        k>>=1;\n            if(k) a=a*a;\n        }\n        return r;\n    }\n\
    \n    static Poly integer_inverses(std::size_t n) {\n        Poly r(n,F{1});\n\
    \        if(n<=1) return r;\n        for(std::size_t i=1;i<n;++i) r[i]=r[i-1]*static_cast<F>(i);\n\
    \        auto inv=inv_unit(r.back());\n        for(auto i=n-1;i>0;--i) {\n   \
    \         r[i]=r[i-1]*inv;\n            inv=inv*static_cast<F>(i);\n        }\n\
    \        return r;\n    }\n\n    Poly log_with(std::span<const F> a,std::span<const\
    \ F> divisions,std::size_t n) {\n        Poly result(n,F{0});\n        if(n<=1)\
    \ return result;\n        Poly derivative(std::min(n,a.size())-1,F{0});\n    \
    \    for(std::size_t i=1;i<=derivative.size();++i) derivative[i-1]=a[i]*static_cast<F>(i);\n\
    \        const auto prod=multiply(derivative,inverse(a,n-1),n-1);\n        for(std::size_t\
    \ i=1;i<n;++i) result[i]=prod[i-1]*divisions[i];\n        return result;\n   \
    \ }\n\n    Poly exp_with(std::span<const F> a,std::span<const F> divisions,std::size_t\
    \ n) {\n        Poly g{F{1}},h{F{1}};\n        while(g.size()<n) {\n         \
    \   const auto m=g.size(),next=grow(m,n),len=next-m;\n            // g = exp(a)\
    \ mod x^m. Only the low len coefficients of 1/g\n            // are needed. Reuse\
    \ the previous inverse and lift its high half.\n            if(h.size()<len) {\n\
    \                const auto k=h.size();\n                auto gh=multiply(g,h,m);\n\
    \                auto high=multiply(h,std::span<const F>(gh).subspan(k),m-k);\n\
    \                for(const auto& x:high) h.push_back(F{0}-x);\n            }\n\
    \            // D=x*d/dx. g*Da-Dg vanishes below x^m, and Dg has degree <m.\n\
    \            // The high block times h is D(a-log g), shifted right by m.\n  \
    \          Poly da(std::min(next,a.size()),F{0});\n            for(std::size_t\
    \ i=1;i<da.size();++i) da[i]=a[i]*static_cast<F>(i);\n            auto residual=multiply(g,da,next);\n\
    \            auto correction=multiply(h,std::span<const F>(residual).subspan(m),len);\n\
    \            for(std::size_t i=0;i<len;++i) correction[i]=correction[i]*divisions[m+i];\n\
    \            auto high=multiply(g,correction,len);\n            g.insert(g.end(),high.begin(),high.end());\n\
    \        }\n        return g;\n    }\n\n    static std::size_t valuation(std::span<const\
    \ F> a,std::size_t n) {\n        std::size_t i=0;\n        for(;i<std::min(a.size(),n)\
    \ && a[i]==F{0};++i) {}\n        return i==std::min(a.size(),n)?n:i;\n    }\n\n\
    public:\n    explicit FormalPowerSeries(Convolution conv) : conv_(std::move(conv))\
    \ {}\n\n    Poly multiply(std::span<const F> a,std::span<const F> b,std::size_t\
    \ n) {\n        if(!n || a.empty() || b.empty()) return Poly(n,F{0});\n      \
    \  auto c=conv_(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));\n\
    \        c.resize(n,F{0});\n        return c;\n    }\n\n    Poly inverse(std::span<const\
    \ F> a,std::size_t n) {\n        if(!n) return {};\n        if(a.empty()) throw\
    \ std::invalid_argument(\"FPS inverse needs a unit constant\");\n        Poly\
    \ g{inv_unit(a[0])};\n        while(g.size()<n) {\n            const auto k=g.size(),m=grow(k,n);\n\
    \            // ag = 1 + x^k e. The low k coefficients of g stay unchanged.\n\
    \            auto ag=multiply(a,g,m);\n            auto high=multiply(g,std::span<const\
    \ F>(ag).subspan(k),m-k);\n            for(const auto& x:high) g.push_back(F{0}-x);\n\
    \        }\n        return g;\n    }\n\n    Poly logarithm(std::span<const F>\
    \ a,std::size_t n) {\n        if(!n) return {};\n        if(a.empty() || !(a[0]==F{1}))\
    \ throw std::invalid_argument(\"FPS log needs constant one\");\n        return\
    \ log_with(a,integer_inverses(n),n);\n    }\n\n    Poly exponential(std::span<const\
    \ F> a,std::size_t n) {\n        if(!n) return {};\n        if(!a.empty() && !(a[0]==F{0}))\
    \ throw std::invalid_argument(\"FPS exp needs constant zero\");\n        return\
    \ exp_with(a,integer_inverses(n),n);\n    }\n\n    Poly power(std::span<const\
    \ F> a,std::uint64_t k,std::size_t n) {\n        Poly result(n,F{0});\n      \
    \  if(!n) return result;\n        if(!k) { result[0]=F{1};return result; }\n \
    \       if(k==1) { std::copy_n(a.begin(),std::min(n,a.size()),result.begin());return\
    \ result; }\n        const auto v=valuation(a,n);\n        if(v==n || (v && k>(n-1)/v))\
    \ return result;\n        const auto shift=v?std::size_t(k)*v:0, len=n-shift;\n\
    \        const auto lead=a[v],scale=inv_unit(lead);\n        const auto src=a.subspan(v,std::min(a.size()-v,len));\n\
    \        Poly normalized(src.begin(),src.end());\n        for(auto& x:normalized)\
    \ x=x*scale;\n        const auto div=integer_inverses(len);\n        auto log=log_with(normalized,div,len);\n\
    \        for(auto& x:log) x=x*static_cast<F>(k);\n        const auto g=exp_with(log,div,len);\n\
    \        const auto c=scalar_power(lead,k);\n        for(std::size_t i=0;i<len;++i)\
    \ result[i+shift]=g[i]*c;\n        return result;\n    }\n\n    // ChooseRoot\
    \ returns an optional scalar square root; either sign is valid.\n    template<class\
    \ ChooseRoot>\n    std::optional<Poly> square_root(std::span<const F> a,std::size_t\
    \ n,ChooseRoot choose) {\n        Poly result(n,F{0});\n        const auto v=valuation(a,n);\n\
    \        if(v==n) return result;\n        if(v&1) return std::nullopt;\n     \
    \   const auto c=choose(a[v]);\n        if(!c || !((*c) * (*c)==a[v])) return\
    \ std::nullopt;\n        const auto half=inv_unit(F{2});\n        const auto len=n-v;\n\
    \        const auto src=a.subspan(v,std::min(a.size()-v,len));\n        Poly g{*c};\n\
    \        while(g.size()<len) {\n            const auto m=grow(g.size(),len);\n\
    \            auto t=multiply(src,inverse(g,m),m);\n            for(std::size_t\
    \ i=0;i<m;++i) t[i]=(t[i]+(i<g.size()?g[i]:F{0}))*half;\n            g=std::move(t);\n\
    \        }\n        std::copy(g.begin(),g.end(),result.begin()+v/2);\n       \
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 8 \"daily/fps/ImplicitAlgebraicSeries.hpp\"\
    \n\nnamespace eez::daily {\n\n// Find y(x) with y(0)=constant and sum_j coeff[j](x)*y(x)^j=0.\n\
    // The derivative with respect to y at (0,constant) must be a unit.\ntemplate<class\
    \ F,class Conv>\nstd::vector<F> implicit_algebraic_series(\n    FormalPowerSeries<F,Conv>&\
    \ ops,const std::vector<std::vector<F>>& coeff,F constant,\n    std::size_t n)\
    \ {\n    using Poly=std::vector<F>;\n    if(!n) return {};\n    F value{0}, derivative{0};\n\
    \    for(auto j=coeff.size();j-- >0;) {\n        derivative=derivative*constant+value;\n\
    \        value=value*constant+(coeff[j].empty()?F{0}:coeff[j][0]);\n    }\n  \
    \  if(!(value==F{0})) throw std::invalid_argument(\"specified constant is not\
    \ a root\");\n    (void)ops.inverse(Poly{derivative},1);\n    Poly y{constant};\n\
    \    while(y.size()<n) {\n        const auto m=y.size()+std::min(y.size(),n-y.size());\n\
    \        Poly f,d;\n        for(auto j=coeff.size();j-- >0;) {\n            d=ops.multiply(d,y,m);\n\
    \            for(std::size_t i=0;i<f.size();++i) d[i]=d[i]+f[i];\n           \
    \ f=ops.multiply(f,y,m);\n            for(std::size_t i=0;i<std::min(m,coeff[j].size());++i)\
    \ f[i]=f[i]+coeff[j][i];\n        }\n        const auto correction=ops.multiply(f,ops.inverse(d,m),m);\n\
    \        y.resize(m,F{0});\n        for(std::size_t i=0;i<m;++i) y[i]=y[i]-correction[i];\n\
    \    }\n    return y;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ImplicitAlgebraicSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/ImplicitAlgebraicSeries.hpp.html\n\
    #include \"FormalPowerSeries.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Find y(x)\
    \ with y(0)=constant and sum_j coeff[j](x)*y(x)^j=0.\n// The derivative with respect\
    \ to y at (0,constant) must be a unit.\ntemplate<class F,class Conv>\nstd::vector<F>\
    \ implicit_algebraic_series(\n    FormalPowerSeries<F,Conv>& ops,const std::vector<std::vector<F>>&\
    \ coeff,F constant,\n    std::size_t n) {\n    using Poly=std::vector<F>;\n  \
    \  if(!n) return {};\n    F value{0}, derivative{0};\n    for(auto j=coeff.size();j--\
    \ >0;) {\n        derivative=derivative*constant+value;\n        value=value*constant+(coeff[j].empty()?F{0}:coeff[j][0]);\n\
    \    }\n    if(!(value==F{0})) throw std::invalid_argument(\"specified constant\
    \ is not a root\");\n    (void)ops.inverse(Poly{derivative},1);\n    Poly y{constant};\n\
    \    while(y.size()<n) {\n        const auto m=y.size()+std::min(y.size(),n-y.size());\n\
    \        Poly f,d;\n        for(auto j=coeff.size();j-- >0;) {\n            d=ops.multiply(d,y,m);\n\
    \            for(std::size_t i=0;i<f.size();++i) d[i]=d[i]+f[i];\n           \
    \ f=ops.multiply(f,y,m);\n            for(std::size_t i=0;i<std::min(m,coeff[j].size());++i)\
    \ f[i]=f[i]+coeff[j][i];\n        }\n        const auto correction=ops.multiply(f,ops.inverse(d,m),m);\n\
    \        y.resize(m,F{0});\n        for(std::size_t i=0;i<m;++i) y[i]=y[i]-correction[i];\n\
    \    }\n    return y;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/fps/FormalPowerSeries.hpp
  isVerificationFile: false
  path: daily/fps/ImplicitAlgebraicSeries.hpp
  requiredBy:
  - tests/daily_formal_and_tensor.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/ImplicitAlgebraicSeries.hpp
layout: document
title: "\u4EE3\u6570\u65B9\u7A0B\u5F0F\u3092\u6E80\u305F\u3059\u5F62\u5F0F\u7684\u51AA\
  \u7D1A\u6570"
---

## 問題

係数が形式的冪級数の方程式 \(P(x,y)=0\) と定数項 \(y(0)\) が与えられる。条件を満たす \(y(x)\) の先頭 \(N\) 項を求める。

## API

`eez::daily::implicit_algebraic_series(fps,coeff,constant,n)`

`fps` は `FormalPowerSeries` の演算オブジェクト。`coeff[j]` は \(y^j\) の係数となる \(x\) の級数を低次順に並べたもの（省略係数は0）。精度0なら検査せず空列を返す。精度が正なら \(P(0,\mathrm{constant})=0\) を要求し、違反は `std::invalid_argument`。\(\partial P/\partial y(0,\mathrm{constant})\) が単元であることも必要で、非単元は逆元計算のエラーとなる。
小標数や合成数法でも、この単元条件と畳み込みの契約を満たせば使える。階乗や次数による除算はしない。指定定数でこの条件を満たす解は一意。単元でない場合に解が存在しないと述べるものではなく、その設定は対象外。
$D$ は $y$ の係数として渡した級数の個数。畳み込み時間 \(M(N)\) は \(M(N)/N\) が非減少とする。

## 計算量

精度 $N>0$ で時間 $O(DM(N))$、追加領域 $O(N)$ と畳み込み領域。$N=0$ は定数。係数型の逆元コストは別で、精度倍化ごとに定数回の逆元を使う。

## 使用例

~~~cpp
#include "daily/fps/ImplicitAlgebraicSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    using F=ntt::mint;
    eez::daily::FormalPowerSeries<F,decltype(&ntt::convolution)> fps(&ntt::convolution);
    const std::vector<std::vector<F>> p{ {-1}, {1}, {0,-1} };
    assert(eez::daily::implicit_algebraic_series(fps,p,F(1),5)==std::vector<F>({1,1,2,5,14}));
}
~~~
