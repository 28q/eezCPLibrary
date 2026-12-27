---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalDivisionServices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalDivisionServices.hpp
  bundledCode: "#line 2 \"daily/algorithm/OptimalDivisionServices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalDivisionServices.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline long double optimal_division_service(std::uint64_t\
    \ n,unsigned a,std::uint32_t x,std::uint32_t y){\n    if(a<2||a>6)throw std::invalid_argument(\"\
    divisor 2..6\");\n    std::map<std::uint64_t,long double> m;\n    auto solve=[&](auto&&\
    \ self,std::uint64_t k)->long double{if(!k)return 0;auto it=m.find(k);if(it!=m.end())return\
    \ it->second;\n        long double s=6.L*y;for(unsigned d=2;d<=6;++d)s+=self(self,k/d);return\
    \ m[k]=std::min(s/5,x+self(self,k/a));};\n    return solve(solve,n);\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptimalDivisionServices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OptimalDivisionServices.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline long double optimal_division_service(std::uint64_t\
    \ n,unsigned a,std::uint32_t x,std::uint32_t y){\n    if(a<2||a>6)throw std::invalid_argument(\"\
    divisor 2..6\");\n    std::map<std::uint64_t,long double> m;\n    auto solve=[&](auto&&\
    \ self,std::uint64_t k)->long double{if(!k)return 0;auto it=m.find(k);if(it!=m.end())return\
    \ it->second;\n        long double s=6.L*y;for(unsigned d=2;d<=6;++d)s+=self(self,k/d);return\
    \ m[k]=std::min(s/5,x+self(self,k/a));};\n    return solve(solve,n);\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OptimalDivisionServices.hpp
  requiredBy:
  - tests/multiset_expansion_13_samples.cpp
  - tests/multiset_expansion_13.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OptimalDivisionServices.hpp
layout: document
title: "\u6C7A\u307E\u3063\u305F\u6570\u3067\u5272\u308B\u65B9\u6CD5\u3068\u30C0\u30A4\
  \u30B9\u3067\u5272\u308B\u65B9\u6CD5\u304B\u3089\u671F\u5F85\u652F\u6255\u984D\u3092\
  \u6700\u5C0F\u306B\u3059\u308B"
---

残数 $n$ に対し、料金 $X$ で $A$ による床除算、または料金 $Y$ で一様六面ダイスの出目による床除算ができる。 残数を0にするまでの最小期待支払額を求める。

## API

`optimal_division_service(n,a,x,y)`。$n$ は64ビット非負整数、$2\le A\le6$、料金は32ビット非負整数。期待値は `long double`。

~~~cpp
#include "daily/algorithm/OptimalDivisionServices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(optimal_division_service(2,2,3,100)==6);
}
~~~

## 正当性と計算量

固定割りの候補は $X+F(\lfloor n/A\rfloor)$。ダイス方針の自己ループ（出目1）を除くと候補は $(6Y+\sum_{d=2}^6F(\lfloor n/d\rfloor))/5$。自己ループ以外は常に小さい残数になるので、小さい残数の最適値を代入し二候補の小さい方をメモする。

訪問した異なる商の数 $S$ に対し時間 $O(S\log(S+2))$、空間 $O(S+\log(n+2))$。
