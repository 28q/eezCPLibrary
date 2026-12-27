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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousCookieExchange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronousCookieExchange.hpp
  bundledCode: "#line 2 \"daily/algorithm/SynchronousCookieExchange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousCookieExchange.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <optional>\n\nnamespace eez::daily\
    \ {\ninline std::optional<unsigned> synchronous_cookie_exchange(std::array<std::uint64_t,3>\
    \ a){\n    for(unsigned steps=0;;++steps){if((a[0]|a[1]|a[2])&1)return steps;if(a[0]==a[1]&&a[1]==a[2])return\
    \ std::nullopt;\n        auto x=a[0]/2,y=a[1]/2,z=a[2]/2;a={y+z,x+z,x+y};}\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SynchronousCookieExchange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SynchronousCookieExchange.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <optional>\n\nnamespace eez::daily\
    \ {\ninline std::optional<unsigned> synchronous_cookie_exchange(std::array<std::uint64_t,3>\
    \ a){\n    for(unsigned steps=0;;++steps){if((a[0]|a[1]|a[2])&1)return steps;if(a[0]==a[1]&&a[1]==a[2])return\
    \ std::nullopt;\n        auto x=a[0]/2,y=a[1]/2,z=a[2]/2;a={y+z,x+z,x+y};}\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SynchronousCookieExchange.hpp
  requiredBy:
  - tests/multiset_expansion_14_samples.cpp
  - tests/multiset_expansion_14.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SynchronousCookieExchange.hpp
layout: document
title: "\u4E09\u4EBA\u5168\u54E1\u304C\u5076\u6570\u500B\u306E\u9593\u3001\u5404\u4EBA\
  \u304C\u4ED6\u306E\u4E8C\u4EBA\u306B\u534A\u5206\u305A\u3064\u6E21\u3059\u4EA4\u63DB\
  \u56DE\u6570\u3092\u6C42\u3081\u308B"
---

三人のクッキー個数が与えられる。全員の個数が偶数なら、各人は手元を半分ずつにして他の二人へ同時に渡す。 初めて一人以上が奇数個になるまでの回数、または永久に起きないことを返す。

## API

`synchronous_cookie_exchange(a)` は非負64ビット3個。永久なら `nullopt`。

~~~cpp
#include "daily/algorithm/SynchronousCookieExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(synchronous_cookie_exchange({4,12,20})==3); assert(!synchronous_cookie_exchange({8,8,8}));
}
~~~

## 正当性と計算量

全員が同じ偶数なら動かない。それ以外で操作を一回行うごとに、任意の二人の差は符号を反転し絶対値が半分になる。従って三人が異なるまま無限に続くことはない。各値を先に半分にしてから足せば64ビット上限でも安全。

初期の最大差を $D$ として時間 $O(\log(D+2))$、空間 $O(1)$。
