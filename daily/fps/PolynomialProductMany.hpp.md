---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_spectrum.cpp
    title: tests/daily_sparse_and_spectrum.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/PolynomialProductMany.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// The coefficient\
    \ ring must be commutative: factors may be reordered.\ntemplate<class F,class\
    \ Multiply>\nstd::vector<F> polynomial_product_many(std::vector<std::vector<F>>\
    \ factors,Multiply multiply,\n    std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ {\n    using Poly=std::vector<F>;\n    if(!limit) return {};\n    F scale{1};\n\
    \    std::multimap<std::size_t,Poly> pending;\n    for(auto& f:factors) {\n  \
    \      if(f.empty()) return {};\n        if(f.size()>limit) f.resize(limit);\n\
    \        if(f.size()==1) scale=scale*f[0];\n        else pending.emplace(f.size(),std::move(f));\n\
    \    }\n    if(pending.empty()) return {scale};\n    while(pending.size()>1) {\n\
    \        auto a=pending.extract(pending.begin()),b=pending.extract(pending.begin());\n\
    \        const auto as=a.key(),bs=b.key();\n        if(as>std::numeric_limits<std::size_t>::max()-(bs-1))\n\
    \            throw std::length_error(\"polynomial product size overflows\");\n\
    \        auto c=multiply(a.mapped(),b.mapped());\n        // Trailing zeroes may\
    \ be omitted by the supplied multiplier.\n        c.resize(std::min(limit,as+bs-1),F{0});\n\
    \        const auto size=c.size();\n        pending.emplace(size,std::move(c));\n\
    \    }\n    auto p=std::move(pending.begin()->second);\n    if(!(scale==F{1}))\
    \ for(auto& x:p) x=x*scale;\n    return p;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n\
    #include <map>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\n// The coefficient ring must be commutative: factors\
    \ may be reordered.\ntemplate<class F,class Multiply>\nstd::vector<F> polynomial_product_many(std::vector<std::vector<F>>\
    \ factors,Multiply multiply,\n    std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ {\n    using Poly=std::vector<F>;\n    if(!limit) return {};\n    F scale{1};\n\
    \    std::multimap<std::size_t,Poly> pending;\n    for(auto& f:factors) {\n  \
    \      if(f.empty()) return {};\n        if(f.size()>limit) f.resize(limit);\n\
    \        if(f.size()==1) scale=scale*f[0];\n        else pending.emplace(f.size(),std::move(f));\n\
    \    }\n    if(pending.empty()) return {scale};\n    while(pending.size()>1) {\n\
    \        auto a=pending.extract(pending.begin()),b=pending.extract(pending.begin());\n\
    \        const auto as=a.key(),bs=b.key();\n        if(as>std::numeric_limits<std::size_t>::max()-(bs-1))\n\
    \            throw std::length_error(\"polynomial product size overflows\");\n\
    \        auto c=multiply(a.mapped(),b.mapped());\n        // Trailing zeroes may\
    \ be omitted by the supplied multiplier.\n        c.resize(std::min(limit,as+bs-1),F{0});\n\
    \        const auto size=c.size();\n        pending.emplace(size,std::move(c));\n\
    \    }\n    auto p=std::move(pending.begin()->second);\n    if(!(scale==F{1}))\
    \ for(auto& x:p) x=x*scale;\n    return p;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/PolynomialProductMany.hpp
  requiredBy:
  - tests/daily_sparse_and_spectrum.cpp
  timestamp: '2026-12-19 03:30:21+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
documentation_of: daily/fps/PolynomialProductMany.hpp
layout: document
title: "\u591A\u9805\u5F0F\u5217\u306E\u4E00\u62EC\u7A4D"
---

## 問題

複数の多項式と、必要なら係数数の上限 \(L\) が与えられる。すべての積、または \(x^L\) 未満の係数を求める。

## API

`polynomial_product_many(factors,multiply[,limit])`

係数環の乗法は可換とする。指定した `multiply(a,b)` に通常の多項式積を計算させる。
末尾の 0 は入力の長さに従って保持する。ただし空の因子が一つでもあれば空列、因子がなければ 1、上限 0 なら空列。
\(K\) は因子数、\(N=1+K+\text{入力係数総数}\)、\(a,b\) は各結合の入力長。\(M(s)\) は出力長 \(s\) の畳み込み時間。

## 計算量

時間 \(O(N+K\log(K+1)+\sum M(a+b-1))\)、保持する係数の総数は \(O(N)\)。畳み込みの作業領域は別。

## 使用例

~~~cpp
#include "daily/fps/PolynomialProductMany.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
#include <vector>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<std::vector<ntt::mint>> f{ {2},{1,1},{2,1} };
    assert(eez::daily::polynomial_product_many(f,ntt::convolution)==std::vector<ntt::mint>({4,6,2}));
}
~~~
