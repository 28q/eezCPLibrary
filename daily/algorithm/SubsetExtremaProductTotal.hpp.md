---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_14.cpp
    title: tests/multiset_expansion_14.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_14_samples.cpp
    title: tests/multiset_expansion_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetExtremaProductTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetExtremaProductTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubsetExtremaProductTotal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetExtremaProductTotal.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t subset_extrema_product_total(std::vector<std::int64_t>\
    \ a){\n    constexpr std::int64_t p=998244353;std::sort(a.begin(),a.end());std::int64_t\
    \ s=0,ans=0;\n    for(auto x:a){x%=p;if(x<0)x+=p;ans=(ans+x*(s+x))%p;s=(2*s+x)%p;}return\
    \ std::uint32_t(ans);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetExtremaProductTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetExtremaProductTotal.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t subset_extrema_product_total(std::vector<std::int64_t>\
    \ a){\n    constexpr std::int64_t p=998244353;std::sort(a.begin(),a.end());std::int64_t\
    \ s=0,ans=0;\n    for(auto x:a){x%=p;if(x<0)x+=p;ans=(ans+x*(s+x))%p;s=(2*s+x)%p;}return\
    \ std::uint32_t(ans);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubsetExtremaProductTotal.hpp
  requiredBy:
  - tests/multiset_expansion_14.cpp
  - tests/multiset_expansion_14_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsetExtremaProductTotal.hpp
layout: document
title: "\u975E\u7A7A\u306E\u5168\u3066\u306E\u6DFB\u5B57\u90E8\u5206\u96C6\u5408\u306B\
  \u3064\u3044\u3066\u6700\u5C0F\u5024\u3068\u6700\u5927\u5024\u306E\u7A4D\u3092\u5408\
  \u8A08\u3059\u308B"
---

整数列から、一個以上の添字を任意に選ぶ。異なる添字の選び方は値が同じでも別とする。 選んだ値の最小値と最大値の積の総和を法998244353で求める。

## API

`subset_extrema_product_total(a)`。符号付き64ビット値に対応し、空列は0。

~~~cpp
#include "daily/algorithm/SubsetExtremaProductTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subset_extrema_product_total({-1,2})==3);
}
~~~

## 正当性と計算量

値（同値なら添字）で整列する。右端 $j$ と左端 $i<j$ を決めると、中の $j-i-1$ 個は各々自由。これまでの左端の重み付き和を $S$ とすれば、現在値 $x$ の寄与は $x(S+x)$、更新は $S\leftarrow2S+x$。単集合は $x^2$ で数えている。

時間 $O(N\log N)$、空間 $O(N)$。
