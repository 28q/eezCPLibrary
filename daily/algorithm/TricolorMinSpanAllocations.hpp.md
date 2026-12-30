---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_35.cpp
    title: tests/multiset_expansion_35.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_35_samples.cpp
    title: tests/multiset_expansion_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorMinSpanAllocations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TricolorMinSpanAllocations.hpp
  bundledCode: "#line 2 \"daily/algorithm/TricolorMinSpanAllocations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorMinSpanAllocations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\ntricolor_min_span_allocations(std::string_view s, std::uint32_t\
    \ mod = 998244353) {\n    if (!mod || s.size() > 3000000)\n        throw std::invalid_argument(\"\
    size or modulus\");\n    unsigned n = static_cast<unsigned>(s.size() / 3);\n \
    \   std::array<unsigned, 3> c{};\n    std::uint64_t sum = 0, ways = 1 % mod;\n\
    \    for (char b : s) {\n        unsigned i = b == 'R' ? 0 : b == 'G' ? 1 : b\
    \ == 'B' ? 2 : 3;\n        if (i == 3 || c[i] >= n)\n            throw std::invalid_argument(\"\
    unbalanced colors\");\n        unsigned x = c[i], y = c[(i + 1) % 3], z = c[(i\
    \ + 2) % 3];\n        if (y > z)\n            std::swap(y, z);\n        auto t\
    \ = x < y ? y : x < z ? z : n;\n        ways = ways * (t - x) % mod;\n       \
    \ ++c[i];\n        sum += *std::max_element(c.begin(), c.end()) - *std::min_element(c.begin(),\
    \ c.end());\n    }\n    if (c[0] != n || c[1] != n || c[2] != n)\n        throw\
    \ std::invalid_argument(\"unbalanced colors\");\n    return {sum, static_cast<std::uint32_t>(ways)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TricolorMinSpanAllocations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorMinSpanAllocations.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\ntricolor_min_span_allocations(std::string_view s, std::uint32_t\
    \ mod = 998244353) {\n    if (!mod || s.size() > 3000000)\n        throw std::invalid_argument(\"\
    size or modulus\");\n    unsigned n = static_cast<unsigned>(s.size() / 3);\n \
    \   std::array<unsigned, 3> c{};\n    std::uint64_t sum = 0, ways = 1 % mod;\n\
    \    for (char b : s) {\n        unsigned i = b == 'R' ? 0 : b == 'G' ? 1 : b\
    \ == 'B' ? 2 : 3;\n        if (i == 3 || c[i] >= n)\n            throw std::invalid_argument(\"\
    unbalanced colors\");\n        unsigned x = c[i], y = c[(i + 1) % 3], z = c[(i\
    \ + 2) % 3];\n        if (y > z)\n            std::swap(y, z);\n        auto t\
    \ = x < y ? y : x < z ? z : n;\n        ways = ways * (t - x) % mod;\n       \
    \ ++c[i];\n        sum += *std::max_element(c.begin(), c.end()) - *std::min_element(c.begin(),\
    \ c.end());\n    }\n    if (c[0] != n || c[1] != n || c[2] != n)\n        throw\
    \ std::invalid_argument(\"unbalanced colors\");\n    return {sum, static_cast<std::uint32_t>(ways)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TricolorMinSpanAllocations.hpp
  requiredBy:
  - tests/multiset_expansion_35.cpp
  - tests/multiset_expansion_35_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TricolorMinSpanAllocations.hpp
layout: document
title: "\u4E09\u8272\u306E\u4F4D\u7F6E\u5217\u306E\u4E00\u5BFE\u4E00\u5272\u5F53\u3067\
  \u7D44\u5185\u4F4D\u7F6E\u5E45\u306E\u7DCF\u548C\u6700\u5C0F\u5316\u3068\u9054\u6210\
  \u6570"
---

三色が同数ずつ並んでいる。区別する各人に三色一個ずつ配り、各人の最大位置と最小位置の差を足す。 幅の合計の最小値と、達成する割当数を指定法で返す。

## API

`tricolor_min_span_allocations(s,mod=998244353)`。色はR/G/B、長さ300万以下。

~~~cpp
#include "daily/algorithm/TricolorMinSpanAllocations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=tricolor_min_span_allocations("RGBRGB");assert(z.first==4 && z.second==2);
}
~~~

## 正当性と計算量

幅の合計は各境界をまたぐ人数の和である。各色を既に持つ人の集合を、現在の色数順に包含するよう保つと、すべての境界で「最多色数−最少色数」の下限を達成する。逆にこの下限の等号には、最多色と最少色を持つ集合の間に中間色集合が入る必要がある。次の玉を入れられるのは、次に大きい集合との差集合（最大なら全員との差）である。

時間 $O(N)$、空間 $O(1)$。
