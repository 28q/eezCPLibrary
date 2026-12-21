---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rational_point_interpolation.cpp
    title: tests/daily_rational_point_interpolation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/RationalPointInterpolation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RationalPointInterpolation.hpp
  bundledCode: "#line 2 \"daily/fps/RationalPointInterpolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/RationalPointInterpolation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Field>\nstruct RationalPointInterpolant {\n    std::vector<Field>\
    \ numerator,denominator; // Low degree first, denominator monic.\n};\n\n// Exact-field\
    \ interpolation with distinct x and degree bounds p+q<n.\ntemplate<class Field>\n\
    std::optional<RationalPointInterpolant<Field>> rational_point_interpolation(\n\
    \    std::span<const Field> x,std::span<const Field> y,std::size_t p,std::size_t\
    \ q) {\n    const auto n=x.size();\n    if (y.size()!=n||p>=n||q>=n-p) throw std::invalid_argument(\"\
    rational interpolation dimensions\");\n    using Poly=std::vector<Field>;\n  \
    \  auto trim=[](Poly& f) { while (!f.empty()&&f.back()==Field{}) f.pop_back();\
    \ };\n    auto evaluate=[](const Poly& f,const Field& a) {\n        Field value{};\n\
    \        for (std::size_t i=f.size();i>0;--i) value=value*a+f[i-1];\n        return\
    \ value;\n    };\n    Poly vanishing{Field{1}},values(n);\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        const Field gap=evaluate(vanishing,x[i]);\n        if\
    \ (gap==Field{}) throw std::invalid_argument(\"repeated rational interpolation\
    \ point\");\n        const Field c=(y[i]-evaluate(values,x[i]))/gap;\n       \
    \ for (std::size_t j=0;j<=i;++j) values[j]=values[j]+vanishing[j]*c;\n       \
    \ vanishing.push_back(Field{});\n        for (std::size_t j=vanishing.size()-1;j>0;--j)\n\
    \            vanishing[j]=vanishing[j-1]-vanishing[j]*x[i];\n        vanishing[0]=Field{}-vanishing[0]*x[i];\n\
    \    }\n    trim(values);\n    if (values.empty()) return RationalPointInterpolant<Field>{{},{Field{1}}};\n\
    \    Poly prev=std::move(vanishing),r=std::move(values),prev_s,s{Field{1}};\n\
    \    while (r.size()-1>p) {\n        const Field inv=Field{1}/r.back();\n    \
    \    const auto count=prev.size()-r.size()+1;\n        Poly next_s=std::move(prev_s);\n\
    \        next_s.resize(std::max(next_s.size(),s.size()+count-1));\n        for\
    \ (std::size_t i=count;i>0;--i) {\n            const auto k=i-1;\n           \
    \ const Field a=prev[k+r.size()-1]*inv;\n            for (std::size_t j=0;j<r.size();++j)\
    \ prev[k+j]=prev[k+j]-a*r[j];\n            for (std::size_t j=0;j<s.size();++j)\
    \ next_s[k+j]=next_s[k+j]-a*s[j];\n        }\n        trim(prev);\n        if\
    \ (prev.empty()) return std::nullopt;\n        trim(next_s);\n        prev.swap(r);\n\
    \        prev_s=std::move(s);\n        s=std::move(next_s);\n    }\n    if (s.size()-1>q)\
    \ return std::nullopt;\n    for (const auto& a:x) if (evaluate(s,a)==Field{})\
    \ return std::nullopt;\n    const Field scale=Field{1}/s.back();\n    for (auto&\
    \ c:r) c=c*scale;\n    for (auto& c:s) c=c*scale;\n    return RationalPointInterpolant<Field>{std::move(r),std::move(s)};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RationalPointInterpolation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/RationalPointInterpolation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Field>\nstruct RationalPointInterpolant {\n    std::vector<Field>\
    \ numerator,denominator; // Low degree first, denominator monic.\n};\n\n// Exact-field\
    \ interpolation with distinct x and degree bounds p+q<n.\ntemplate<class Field>\n\
    std::optional<RationalPointInterpolant<Field>> rational_point_interpolation(\n\
    \    std::span<const Field> x,std::span<const Field> y,std::size_t p,std::size_t\
    \ q) {\n    const auto n=x.size();\n    if (y.size()!=n||p>=n||q>=n-p) throw std::invalid_argument(\"\
    rational interpolation dimensions\");\n    using Poly=std::vector<Field>;\n  \
    \  auto trim=[](Poly& f) { while (!f.empty()&&f.back()==Field{}) f.pop_back();\
    \ };\n    auto evaluate=[](const Poly& f,const Field& a) {\n        Field value{};\n\
    \        for (std::size_t i=f.size();i>0;--i) value=value*a+f[i-1];\n        return\
    \ value;\n    };\n    Poly vanishing{Field{1}},values(n);\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        const Field gap=evaluate(vanishing,x[i]);\n        if\
    \ (gap==Field{}) throw std::invalid_argument(\"repeated rational interpolation\
    \ point\");\n        const Field c=(y[i]-evaluate(values,x[i]))/gap;\n       \
    \ for (std::size_t j=0;j<=i;++j) values[j]=values[j]+vanishing[j]*c;\n       \
    \ vanishing.push_back(Field{});\n        for (std::size_t j=vanishing.size()-1;j>0;--j)\n\
    \            vanishing[j]=vanishing[j-1]-vanishing[j]*x[i];\n        vanishing[0]=Field{}-vanishing[0]*x[i];\n\
    \    }\n    trim(values);\n    if (values.empty()) return RationalPointInterpolant<Field>{{},{Field{1}}};\n\
    \    Poly prev=std::move(vanishing),r=std::move(values),prev_s,s{Field{1}};\n\
    \    while (r.size()-1>p) {\n        const Field inv=Field{1}/r.back();\n    \
    \    const auto count=prev.size()-r.size()+1;\n        Poly next_s=std::move(prev_s);\n\
    \        next_s.resize(std::max(next_s.size(),s.size()+count-1));\n        for\
    \ (std::size_t i=count;i>0;--i) {\n            const auto k=i-1;\n           \
    \ const Field a=prev[k+r.size()-1]*inv;\n            for (std::size_t j=0;j<r.size();++j)\
    \ prev[k+j]=prev[k+j]-a*r[j];\n            for (std::size_t j=0;j<s.size();++j)\
    \ next_s[k+j]=next_s[k+j]-a*s[j];\n        }\n        trim(prev);\n        if\
    \ (prev.empty()) return std::nullopt;\n        trim(next_s);\n        prev.swap(r);\n\
    \        prev_s=std::move(s);\n        s=std::move(next_s);\n    }\n    if (s.size()-1>q)\
    \ return std::nullopt;\n    for (const auto& a:x) if (evaluate(s,a)==Field{})\
    \ return std::nullopt;\n    const Field scale=Field{1}/s.back();\n    for (auto&\
    \ c:r) c=c*scale;\n    for (auto& c:s) c=c*scale;\n    return RationalPointInterpolant<Field>{std::move(r),std::move(s)};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/RationalPointInterpolation.hpp
  requiredBy:
  - tests/daily_rational_point_interpolation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/RationalPointInterpolation.hpp
layout: document
title: "\u6709\u7406\u95A2\u6570\u306E\u70B9\u88DC\u9593"
---

## 問題

相異なる \(N\) 個の点 \(x_i\)、値 \(y_i\)、次数上限 \(p,q\) が与えられる。
すべての点で \(Q(x_i)\ne 0\) かつ \(P(x_i)/Q(x_i)=y_i\) を満たす
\(\deg P\le p,\ \deg Q\le q\) の有理関数を求める。
\(p+q<N\) とし、存在する場合は同じ有理関数に一意に定まる。

## API

- `rational_point_interpolation<Field>(x,y,p,q)`:
  点と値は同じ長さの `span<const Field>`。係数型は厳密な体とする。
- 存在する場合、`numerator,denominator` に低次から係数を格納した
  既約の分子・分母を返す。分母の最高次係数は \(1\)、ゼロ多項式は空配列。
  存在しない場合は `std::nullopt`。
- サイズ不一致、点の重複、または \(p+q\ge N\) は `std::invalid_argument`。
- \(F(x_i)=y_i\) の補間多項式と \(M(X)=\prod_i(X-x_i)\) を作る。
  \((M,0),(F,1)\) に多項式 Euclid 法の行演算を適用し、
  \(P\equiv QF\pmod M\) を満たす基底を更新する。
  最初に分子次数が上限以下になった候補に対して、分母次数と点上の極を検査する。

## 計算量

時間 \(O(N^2)\) 体演算、空間 \(O(N)\)。

## 使用例

~~~cpp
#include "daily/fps/RationalPointInterpolation.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>

int main() {
    using F=eez::daily::ModInt<998244353>;
    std::vector<F> x{0,1,2};
    std::vector<F> y{F{1}/F{2},F{1}/F{3},F{1}/F{4}};
    auto r=eez::daily::rational_point_interpolation<F>(x,y,0,1);
    assert(r && r->numerator==std::vector<F>{1} && (r->denominator==std::vector<F>{2,1}));
}
~~~
