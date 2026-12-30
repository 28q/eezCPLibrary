---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_counts_and_cg.cpp
    title: tests/daily_counts_and_cg.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PartialBellPolynomials.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PartialBellPolynomials.hpp
  bundledCode: "#line 2 \"daily/math/PartialBellPolynomials.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PartialBellPolynomials.hpp.html\n\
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
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 7 \"daily/math/PartialBellPolynomials.hpp\"\
    \n#include <limits>\n#line 11 \"daily/math/PartialBellPolynomials.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// table[m][k] counts weighted partitions of m labels into exactly\
    \ k blocks.\n// weights[j-1] is the multiplicative weight for a block of size\
    \ j.\ntemplate<class T>\nstd::vector<std::vector<T>> partial_bell_polynomials(std::span<const\
    \ T> weights,\n    std::size_t n,std::size_t max_blocks) {\n    if(n==std::numeric_limits<std::size_t>::max()\
    \ ||\n       max_blocks==std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"Bell table too large\");\n    std::vector<std::vector<T>>\
    \ out(n+1,std::vector<T>(max_blocks+1,T{0}));\n    out[0][0]=T{1};\n    if(!max_blocks\
    \ || !n || weights.empty()) return out;\n    const auto cap=weights.size()<n?weights.size():n;\n\
    \    std::vector<T> choose(cap,T{0});\n    choose[0]=T{1};\n    for(std::size_t\
    \ m=1;m<=n;++m) {\n        const auto jm=m<cap?m:cap,km=m<max_blocks?m:max_blocks;\n\
    \        for(std::size_t j=1;j<=jm;++j) {\n            const auto w=choose[j-1]*weights[j-1];\n\
    \            const auto lim=km<m-j+1?km:m-j+1;\n            for(std::size_t k=1;k<=lim;++k)\n\
    \                out[m][k]=out[m][k]+w*out[m-j][k-1];\n        }\n        const\
    \ auto next=m<cap?m:cap-1;\n        for(auto j=next;j>0;--j) choose[j]=choose[j]+choose[j-1];\n\
    \    }\n    return out;\n}\n// Coefficients for sizes 0..n and exactly k blocks\
    \ via (sum w[j]*x^j/j!)^k / k!.\ntemplate<class F,class Conv>\nstd::vector<F>\
    \ partial_bell_column(std::span<const F> weights,std::size_t n,std::size_t k,\n\
    \                                  FormalPowerSeries<F,Conv>& fps) {\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    Bell column too large\");\n    if(!k || k>n || weights.empty()) {\n        std::vector<F>\
    \ out(n+1,F{0});\n        if(!k) out[0]=F{1};\n        return out;\n    }\n  \
    \  std::vector<F> inv_factorial(n+1,F{1});\n    F fact{1};\n    for(std::size_t\
    \ j=1;j<=n;++j) fact=fact*static_cast<F>(j);\n    inv_factorial[n]=fps.inverse(std::vector<F>{fact},1)[0];\n\
    \    for(auto j=n;j>0;--j) inv_factorial[j-1]=inv_factorial[j]*static_cast<F>(j);\n\
    \    std::vector<F> egf(std::min(weights.size(),n)+1,F{0});\n    for(std::size_t\
    \ j=1;j<egf.size();++j) egf[j]=weights[j-1]*inv_factorial[j];\n    auto out=fps.power(egf,static_cast<std::uint64_t>(k),n+1);\n\
    \    fact=F{1};\n    for(std::size_t j=0;j<=n;++j) {\n        if(j) fact=fact*static_cast<F>(j);\n\
    \        out[j]=out[j]*fact*inv_factorial[k];\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PartialBellPolynomials.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PartialBellPolynomials.hpp.html\n\
    #include \"../fps/FormalPowerSeries.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// table[m][k] counts weighted\
    \ partitions of m labels into exactly k blocks.\n// weights[j-1] is the multiplicative\
    \ weight for a block of size j.\ntemplate<class T>\nstd::vector<std::vector<T>>\
    \ partial_bell_polynomials(std::span<const T> weights,\n    std::size_t n,std::size_t\
    \ max_blocks) {\n    if(n==std::numeric_limits<std::size_t>::max() ||\n      \
    \ max_blocks==std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    Bell table too large\");\n    std::vector<std::vector<T>> out(n+1,std::vector<T>(max_blocks+1,T{0}));\n\
    \    out[0][0]=T{1};\n    if(!max_blocks || !n || weights.empty()) return out;\n\
    \    const auto cap=weights.size()<n?weights.size():n;\n    std::vector<T> choose(cap,T{0});\n\
    \    choose[0]=T{1};\n    for(std::size_t m=1;m<=n;++m) {\n        const auto\
    \ jm=m<cap?m:cap,km=m<max_blocks?m:max_blocks;\n        for(std::size_t j=1;j<=jm;++j)\
    \ {\n            const auto w=choose[j-1]*weights[j-1];\n            const auto\
    \ lim=km<m-j+1?km:m-j+1;\n            for(std::size_t k=1;k<=lim;++k)\n      \
    \          out[m][k]=out[m][k]+w*out[m-j][k-1];\n        }\n        const auto\
    \ next=m<cap?m:cap-1;\n        for(auto j=next;j>0;--j) choose[j]=choose[j]+choose[j-1];\n\
    \    }\n    return out;\n}\n// Coefficients for sizes 0..n and exactly k blocks\
    \ via (sum w[j]*x^j/j!)^k / k!.\ntemplate<class F,class Conv>\nstd::vector<F>\
    \ partial_bell_column(std::span<const F> weights,std::size_t n,std::size_t k,\n\
    \                                  FormalPowerSeries<F,Conv>& fps) {\n    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n\
    \    if(n==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    Bell column too large\");\n    if(!k || k>n || weights.empty()) {\n        std::vector<F>\
    \ out(n+1,F{0});\n        if(!k) out[0]=F{1};\n        return out;\n    }\n  \
    \  std::vector<F> inv_factorial(n+1,F{1});\n    F fact{1};\n    for(std::size_t\
    \ j=1;j<=n;++j) fact=fact*static_cast<F>(j);\n    inv_factorial[n]=fps.inverse(std::vector<F>{fact},1)[0];\n\
    \    for(auto j=n;j>0;--j) inv_factorial[j-1]=inv_factorial[j]*static_cast<F>(j);\n\
    \    std::vector<F> egf(std::min(weights.size(),n)+1,F{0});\n    for(std::size_t\
    \ j=1;j<egf.size();++j) egf[j]=weights[j-1]*inv_factorial[j];\n    auto out=fps.power(egf,static_cast<std::uint64_t>(k),n+1);\n\
    \    fact=F{1};\n    for(std::size_t j=0;j<=n;++j) {\n        if(j) fact=fact*static_cast<F>(j);\n\
    \        out[j]=out[j]*fact*inv_factorial[k];\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/fps/FormalPowerSeries.hpp
  isVerificationFile: false
  path: daily/math/PartialBellPolynomials.hpp
  requiredBy:
  - tests/daily_counts_and_cg.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-bell-column-fixed-k.test.cpp
documentation_of: daily/math/PartialBellPolynomials.hpp
layout: document
title: "\u90E8\u5206 Bell \u591A\u9805\u5F0F\uFF08\u30D6\u30ED\u30C3\u30AF\u6570\u30FB\
  \u30B5\u30A4\u30BA\u5225\u91CD\u307F\u4ED8\u304D\u96C6\u5408\u5206\u5272\uFF09"
---

## 問題

区別できる $$n$$ 個の要素と、大きさごとのブロック重みが与えられる。ちょうど $$k$$ ブロックに分割したときの重み積の和を求める。

## API

`partial_bell_polynomials<T>(weights,n,max_blocks), partial_bell_column<F>(weights,n,k,fps)`

添字 $$j-1$$ を大きさ $$j$$ のブロックの重みとし、入力外の大きさは重み 0。
表の要素 `out[m][k]` は $m$ 個のラベル付き要素を $k$ ブロックに分けた結果。加算・乗算を使うが、除算は使わない。
列の要素 `out[m]` はブロック数を $k$ に固定した結果。空集合の0ブロック分割の重みは1。
列で $k=0$、$k>N$、または重み配列が空なら、FPSを呼ばず結果を返す。
それ以外では $N!$ が逆元を持つ必要がある。`k >= 2` で冪が打ち切り範囲に残る場合、指数型母関数の最初の非零係数も逆元を持つ必要がある。$$S$$ は重みの長さ、$$M(N)$$ は畳み込み時間。
全重みを 1 にすると、第 2 種 Stirling 数になる。

## 計算量

表の行数を $A=N+1$、列数を $B=K+1$ とする。ブロック重みがあり $N>0$ のとき、時間 $O(AB\min(N,S))$、領域 $O(AB)$。重みが空なら表を初期化するだけ。列だけを求める場合は時間 $O(M(N)+N)$、追加領域 $O(N)$ と畳み込み領域。

## 使用例

~~~cpp
#include "daily/math/PartialBellPolynomials.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long long> w{1,1,1,1};
    const auto a=eez::daily::partial_bell_polynomials<long long>(w,4,3);
    assert(a[4][2]==7 && a[4][3]==6);
}
~~~
