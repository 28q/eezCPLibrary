---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MultiplicativeIndexTriples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultiplicativeIndexTriples.hpp
  bundledCode: "#line 2 \"daily/algorithm/MultiplicativeIndexTriples.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MultiplicativeIndexTriples.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\ninline std::uint64_t multiplicative_index_triples(std::span<const\
    \ std::uint32_t> a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"triple count input\");\n    std::map<std::uint32_t,\
    \ U> f;\n    for (auto v : a)\n        ++f[v];\n    auto c2 = [](U n) { return\
    \ n >= 2 ? n * (n - 1) / 2 : 0; };\n    auto c3 = [](U n) { return n >= 3 ? n\
    \ * (n - 1) * (n - 2) / 6 : 0; };\n    U z = f[0], o = f[1], ans = c3(z) + c2(z)\
    \ * (a.size() - z) + c3(o);\n    f.erase(0);\n    f.erase(1);\n    if (f.empty())\n\
    \        return ans;\n    auto largest = f.rbegin()->first;\n    for (auto x =\
    \ f.begin(); x != f.end(); ++x) {\n        ans += o * c2(x->second);\n       \
    \ for (auto y = x; y != f.end(); ++y) {\n            U prod = U(x->first) * y->first;\n\
    \            if (prod > largest)\n                break;\n            auto t =\
    \ f.find(static_cast<std::uint32_t>(prod));\n            if (t != f.end())\n \
    \               ans += (x == y ? c2(x->second) : x->second * y->second) * t->second;\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MultiplicativeIndexTriples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MultiplicativeIndexTriples.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\ninline std::uint64_t multiplicative_index_triples(std::span<const\
    \ std::uint32_t> a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"triple count input\");\n    std::map<std::uint32_t,\
    \ U> f;\n    for (auto v : a)\n        ++f[v];\n    auto c2 = [](U n) { return\
    \ n >= 2 ? n * (n - 1) / 2 : 0; };\n    auto c3 = [](U n) { return n >= 3 ? n\
    \ * (n - 1) * (n - 2) / 6 : 0; };\n    U z = f[0], o = f[1], ans = c3(z) + c2(z)\
    \ * (a.size() - z) + c3(o);\n    f.erase(0);\n    f.erase(1);\n    if (f.empty())\n\
    \        return ans;\n    auto largest = f.rbegin()->first;\n    for (auto x =\
    \ f.begin(); x != f.end(); ++x) {\n        ans += o * c2(x->second);\n       \
    \ for (auto y = x; y != f.end(); ++y) {\n            U prod = U(x->first) * y->first;\n\
    \            if (prod > largest)\n                break;\n            auto t =\
    \ f.find(static_cast<std::uint32_t>(prod));\n            if (t != f.end())\n \
    \               ans += (x == y ? c2(x->second) : x->second * y->second) * t->second;\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MultiplicativeIndexTriples.hpp
  requiredBy:
  - tests/multiset_expansion_19.cpp
  - tests/multiset_expansion_19_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MultiplicativeIndexTriples.hpp
layout: document
title: "\u4E09\u3064\u306E\u7570\u306A\u308B\u6DFB\u5B57\u3067\u4E00\u5024\u304C\u4ED6\
  \u4E8C\u5024\u306E\u7A4D\u3068\u306A\u308B\u9078\u3073\u65B9\u3092\u91CD\u8907\u306A\
  \u304F\u6570\u3048\u308B"
---

非負整数の列が与えられる。三つの異なる添字を選び、その三値のいずれかが他の二値の積なら一組とする。複数の等式を満たしても同じ三添字は一回だけ数える。 条件を満たす添字三つ組の個数を返す。

## API

`multiplicative_index_triples(values)`。非負32ビット整数100万件以下。答えは64ビット整数。

~~~cpp
#include "daily/algorithm/MultiplicativeIndexTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,0,1,2,2,4}; assert(multiplicative_index_triples(a)==6);
}
~~~

## 正当性と計算量

0を含む三つ組は0が二個以上なら成立。残りの正の値を昇順 $x\le y\le z$ に並べると $xy=z$ を調べればよい。$x=1$ は $(1,1,1)$ と $(1,y,y)$ に分ける。$2\le x\le y$ では $xy>y$ なので、各値の頻数の積（$x=y$ なら二項係数）で一回だけ数えられる。

異なる値数 $D$ として時間 $O((N+D^2)\log(D+2))$、空間 $O(D)$。
