---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_bivariate_series_inverse.cpp
    title: tests/daily_bivariate_series_inverse.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
    title: verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/BivariateSeriesInverse.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/BivariateSeriesInverse.hpp
  bundledCode: "#line 2 \"daily/fps/BivariateSeriesInverse.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/BivariateSeriesInverse.hpp.html\n\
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
    \ return result;\n    }\n};\n}  // namespace eez::daily\n#line 6 \"daily/fps/BivariateSeriesInverse.hpp\"\
    \n#include <limits>\n#line 10 \"daily/fps/BivariateSeriesInverse.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Return 1/f modulo (x^height,y^width). Input and output use\
    \ row-major x then y.\ntemplate<class Field,class Convolution>\nstd::vector<Field>\
    \ bivariate_series_inverse(std::span<const Field> f,std::size_t height,\n    \
    \                                         std::size_t width,Convolution&& convolution)\
    \ {\n    using V=std::vector<Field>;\n    const auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if (width&&height>max/width) throw std::length_error(\"bivariate series size\"\
    );\n    if (f.size()!=height*width) throw std::invalid_argument(\"bivariate series\
    \ shape\");\n    if (f.empty()) return {};\n    const bool transpose=width>height;\n\
    \    V transposed;\n    if (transpose) {\n        transposed.resize(f.size());\n\
    \        for (std::size_t i=0;i<height;++i)\n            for (std::size_t j=0;j<width;++j)\
    \ transposed[j*height+i]=f[i*width+j];\n        f=transposed;\n        std::swap(height,width);\n\
    \    }\n    if (width>max/2+1) throw std::length_error(\"bivariate packing stride\"\
    );\n    const auto stride=width+(width-1);\n    if (height-1>(max-width)/stride)\
    \ throw std::length_error(\"bivariate packed size\");\n    const auto packed_size=[&](std::size_t\
    \ rows) { return (rows-1)*stride+width; };\n    auto convolve=[&](std::span<const\
    \ Field> a,std::span<const Field> b) {\n        if (!a.empty()&&a.size()-1>max-b.size())\
    \ throw std::length_error(\"bivariate convolution size\");\n        return convolution(a,b);\n\
    \    };\n    FormalPowerSeries<Field,decltype(convolve)> univariate(convolve);\n\
    \    if (width==1) return univariate.inverse(f,height);\n    V g=univariate.inverse(f.first(width),width);\n\
    \    const auto pack=[&](std::span<const Field> a,std::size_t rows) {\n      \
    \  V packed(packed_size(rows));\n        for (std::size_t i=0;i<rows;++i)\n  \
    \          std::copy_n(a.data()+i*width,width,packed.data()+i*stride);\n     \
    \   return packed;\n    };\n    for (std::size_t ready=1;ready<height;) {\n  \
    \      const auto count=std::min(ready,height-ready),next=ready+count;\n     \
    \   const auto b=pack(g,ready);\n        V error(packed_size(count));\n      \
    \  {\n            auto product=convolve(pack(f,next),b);\n            product.resize(packed_size(next),Field{});\n\
    \            for (std::size_t i=0;i<count;++i)\n                for (std::size_t\
    \ j=0;j<width;++j)\n                    error[i*stride+j]=Field{}-product[(ready+i)*stride+j];\n\
    \        }\n        auto append=convolve(b,error);\n        append.resize(packed_size(count),Field{});\n\
    \        g.resize(next*width);\n        for (std::size_t i=0;i<count;++i)\n  \
    \          std::copy_n(append.data()+i*stride,width,g.data()+(ready+i)*width);\n\
    \        ready=next;\n    }\n    if (!transpose) return g;\n    for (std::size_t\
    \ i=0;i<height;++i)\n        for (std::size_t j=0;j<width;++j) transposed[j*height+i]=g[i*width+j];\n\
    \    return transposed;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/BivariateSeriesInverse.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/BivariateSeriesInverse.hpp.html\n\
    #include \"FormalPowerSeries.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// Return 1/f modulo (x^height,y^width). Input and output\
    \ use row-major x then y.\ntemplate<class Field,class Convolution>\nstd::vector<Field>\
    \ bivariate_series_inverse(std::span<const Field> f,std::size_t height,\n    \
    \                                         std::size_t width,Convolution&& convolution)\
    \ {\n    using V=std::vector<Field>;\n    const auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if (width&&height>max/width) throw std::length_error(\"bivariate series size\"\
    );\n    if (f.size()!=height*width) throw std::invalid_argument(\"bivariate series\
    \ shape\");\n    if (f.empty()) return {};\n    const bool transpose=width>height;\n\
    \    V transposed;\n    if (transpose) {\n        transposed.resize(f.size());\n\
    \        for (std::size_t i=0;i<height;++i)\n            for (std::size_t j=0;j<width;++j)\
    \ transposed[j*height+i]=f[i*width+j];\n        f=transposed;\n        std::swap(height,width);\n\
    \    }\n    if (width>max/2+1) throw std::length_error(\"bivariate packing stride\"\
    );\n    const auto stride=width+(width-1);\n    if (height-1>(max-width)/stride)\
    \ throw std::length_error(\"bivariate packed size\");\n    const auto packed_size=[&](std::size_t\
    \ rows) { return (rows-1)*stride+width; };\n    auto convolve=[&](std::span<const\
    \ Field> a,std::span<const Field> b) {\n        if (!a.empty()&&a.size()-1>max-b.size())\
    \ throw std::length_error(\"bivariate convolution size\");\n        return convolution(a,b);\n\
    \    };\n    FormalPowerSeries<Field,decltype(convolve)> univariate(convolve);\n\
    \    if (width==1) return univariate.inverse(f,height);\n    V g=univariate.inverse(f.first(width),width);\n\
    \    const auto pack=[&](std::span<const Field> a,std::size_t rows) {\n      \
    \  V packed(packed_size(rows));\n        for (std::size_t i=0;i<rows;++i)\n  \
    \          std::copy_n(a.data()+i*width,width,packed.data()+i*stride);\n     \
    \   return packed;\n    };\n    for (std::size_t ready=1;ready<height;) {\n  \
    \      const auto count=std::min(ready,height-ready),next=ready+count;\n     \
    \   const auto b=pack(g,ready);\n        V error(packed_size(count));\n      \
    \  {\n            auto product=convolve(pack(f,next),b);\n            product.resize(packed_size(next),Field{});\n\
    \            for (std::size_t i=0;i<count;++i)\n                for (std::size_t\
    \ j=0;j<width;++j)\n                    error[i*stride+j]=Field{}-product[(ready+i)*stride+j];\n\
    \        }\n        auto append=convolve(b,error);\n        append.resize(packed_size(count),Field{});\n\
    \        g.resize(next*width);\n        for (std::size_t i=0;i<count;++i)\n  \
    \          std::copy_n(append.data()+i*stride,width,g.data()+(ready+i)*width);\n\
    \        ready=next;\n    }\n    if (!transpose) return g;\n    for (std::size_t\
    \ i=0;i<height;++i)\n        for (std::size_t j=0;j<width;++j) transposed[j*height+i]=g[i*width+j];\n\
    \    return transposed;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/fps/FormalPowerSeries.hpp
  isVerificationFile: false
  path: daily/fps/BivariateSeriesInverse.hpp
  requiredBy:
  - tests/daily_bivariate_series_inverse.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-inv-bivariate-fps.test.cpp
documentation_of: daily/fps/BivariateSeriesInverse.hpp
layout: document
title: "2 \u5909\u6570\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143"
---

## 問題

2 変数の形式的冪級数 \\(f(x,y)\\) の長方形係数表に対して、
\\(f(x,y)g(x,y)\equiv1\pmod{(x^N,y^M)}\\) を満たす \\(g\\) の同じ範囲の係数を求める。

## API

`bivariate_series_inverse<Field>(f,N,M,convolution)`:
入力と出力は row-major で、\\([x^iy^j]f\\) は f[i*M+j]。
$N=0$ または $M=0$ なら入力も空であること。両方が整合した空の場合は定数項の逆元や畳み込みを呼ばず空列を返す。
要素数が $NM$ と一致しない場合は `std::invalid_argument`。
サイズが表現できなければ std::length_error。

convolution は二つの係数 span を受け取り、通常の1変数多項式の積を低次数順に返す。畳み込みは渡された係数列の通常の積として正しい必要があり、別の法や任意の打ち切りで返すものではない。
係数には加減乗算と定数項の逆元が必要。厳密な体、または利用可能な
逆元演算を持つ可換環で \\(f(0,0)\\) が単元であること。非単元は std::domain_error。
畳み込み側の長さ制限は、$NM$ だけでなくパックした1次元の入力・出力長にも適用される。
一辺が1なら1変数逆元に帰着し、内部で軸を必要に応じて交換してから元の並びで返す。

## 計算量

長い辺を \\(H\\)、短い辺を \\(W\\) とする。1 変数の逆元で最初の行を作り、
長い辺方向の有効行数を毎段ほぼ倍増する。
各段で長さ \\(O(W\min(2^j,H))\\) の通常畳み込みを定数回行う。
たとえば NTT なら時間 \\(O(NM\log(NM))\\)。畳み込み側を除く作業領域は \\(O(NM)\\)。

\\(x^k\\) まで正しい逆元 \\(g\\) に対して、\\(g+g(1-fg)\\) の誤差は
\\((1-fg)^2\\) になる。補正の低い \\(k\\) 行はゼロなので、新しい行だけを追加できる。
\\(y\\) 指数の和が \\(2W-2\\) 以下なので、行の間隔を \\(2W-1\\) とするパックでは行をまたいで混ざらない。

[Library Checker: Inv of Bivariate Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d) の公式生成ケースで確認した。

## 使用例

~~~cpp
#include "daily/fps/BivariateSeriesInverse.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<ntt998::mint> f{1,-1,-1,0};
    const auto g=bivariate_series_inverse<ntt998::mint>(f,2,2,ntt998::convolution);
    assert(g[0].val()==1&&g[1].val()==1&&g[2].val()==1&&g[3].val()==2);
}
~~~
