---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_series_and_factorization.cpp
    title: tests/daily_series_and_factorization.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-daily-kth-recurrence-rational.test.cpp
    title: verify/verify-yosupo-other/yosupo-daily-kth-recurrence-rational.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/RationalFunctionCoefficient.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// [x^n] P(x)/Q(x), where Q(0) is a unit in the coefficient\
    \ ring.\ntemplate<class T,class Convolution,class Inverse>\nT rational_function_coefficient(std::vector<T>\
    \ p,std::vector<T> q,std::uint64_t n,\n                                  const\
    \ T& zero,Convolution conv,Inverse inv) {\n    const auto trim=[&](auto& a){ while(!a.empty()&&a.back()==zero)\
    \ a.pop_back(); };\n    const auto extract=[&](const auto& a,std::size_t parity){\n\
    \        std::vector<T> b;\n        b.reserve(a.size()/2+(parity==0&&a.size()%2));\n\
    \        for(std::size_t i=parity;i<a.size();) {\n            b.push_back(a[i]);\n\
    \            if(a.size()-i<=2) break;\n            i+=2;\n        }\n        trim(b);return\
    \ b;\n    };\n    trim(p);trim(q);\n    if(q.empty()||q[0]==zero) throw std::invalid_argument(\"\
    nonunit denominator constant\");\n    while(n&&!p.empty()) {\n        auto reflected=q;\n\
    \        for(std::size_t i=1;i<reflected.size();) {\n            reflected[i]=zero-reflected[i];\n\
    \            if(reflected.size()-i<=2) break;\n            i+=2;\n        }\n\
    \        p=extract(conv(p,reflected),n&1);\n        q=extract(conv(q,reflected),0);\n\
    \        n>>=1;\n    }\n    return p.empty() ? zero : p[0]*inv(q[0]);\n}\n\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// [x^n] P(x)/Q(x),\
    \ where Q(0) is a unit in the coefficient ring.\ntemplate<class T,class Convolution,class\
    \ Inverse>\nT rational_function_coefficient(std::vector<T> p,std::vector<T> q,std::uint64_t\
    \ n,\n                                  const T& zero,Convolution conv,Inverse\
    \ inv) {\n    const auto trim=[&](auto& a){ while(!a.empty()&&a.back()==zero)\
    \ a.pop_back(); };\n    const auto extract=[&](const auto& a,std::size_t parity){\n\
    \        std::vector<T> b;\n        b.reserve(a.size()/2+(parity==0&&a.size()%2));\n\
    \        for(std::size_t i=parity;i<a.size();) {\n            b.push_back(a[i]);\n\
    \            if(a.size()-i<=2) break;\n            i+=2;\n        }\n        trim(b);return\
    \ b;\n    };\n    trim(p);trim(q);\n    if(q.empty()||q[0]==zero) throw std::invalid_argument(\"\
    nonunit denominator constant\");\n    while(n&&!p.empty()) {\n        auto reflected=q;\n\
    \        for(std::size_t i=1;i<reflected.size();) {\n            reflected[i]=zero-reflected[i];\n\
    \            if(reflected.size()-i<=2) break;\n            i+=2;\n        }\n\
    \        p=extract(conv(p,reflected),n&1);\n        q=extract(conv(q,reflected),0);\n\
    \        n>>=1;\n    }\n    return p.empty() ? zero : p[0]*inv(q[0]);\n}\n\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/RationalFunctionCoefficient.hpp
  requiredBy:
  - tests/daily_series_and_factorization.cpp
  timestamp: '2026-12-19 02:00:46+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-daily-kth-recurrence-rational.test.cpp
documentation_of: daily/fps/RationalFunctionCoefficient.hpp
layout: document
title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
---

多項式 $P,Q$ と非負整数 $k$ に対して、形式的冪級数 $P(x)/Q(x)$ の係数 $[x^k]$ を求める。

## API

- `rational_function_coefficient(p,q,k,zero,conv,inv)`：係数は低次順の `std::vector<T>`。分子・分母を値渡しで受け取り、末尾の零を切る。可換環上で $Q(0)$ が単元であること。空の分母や定数項0は `std::invalid_argument`。零でない非単元の検出は逆元コールバックの責任。
- `conv(a,b)` は通常の積。末尾の零はなくてもよい。`inv` は単元の逆元を返す。
- 分子は空でも、次数が分母以上でもよい。空または計算中に零となる分子では `zero` を返し、逆元コールバックは呼ばない。`k` は符号なし64ビット整数。

## 計算量

$D$ を係数列の最大長、$M(D)$ を畳み込み時間として $k\ge2$ で $O(D+M(D)\log k)$（最後の逆元計算を除く）。$k=0$ は末尾零除去などに $O(D)$、$k=1$ では畳み込みを高々2回行う。追加領域は畳み込みを除いて $O(D)$。$Q(-x)$ を掛けて偶数項か奇数項を残す操作を繰り返す。

~~~cpp
#include "daily/fps/RationalFunctionCoefficient.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<ntt::mint> p{0,1},q{1,-1,-1};
    auto f=eez::daily::rational_function_coefficient(
        p,q,10,ntt::mint{0},ntt::convolution,[](ntt::mint v){return v.inv();});
    assert(f.val()==55);
}
~~~
