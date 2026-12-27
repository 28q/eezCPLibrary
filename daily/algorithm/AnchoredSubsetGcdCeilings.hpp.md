---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredSubsetGcdCeilings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchoredSubsetGcdCeilings.hpp
  bundledCode: "#line 2 \"daily/algorithm/AnchoredSubsetGcdCeilings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredSubsetGcdCeilings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ anchored_subset_gcd_ceilings(std::span<const std::uint32_t> a,\n           \
    \                                                    std::size_t k, unsigned limit\
    \ = 1000000) {\n    if (!k || k > a.size() || limit > 10000000)\n        throw\
    \ std::invalid_argument(\"allowed k and sieve cap\");\n    auto u = *std::max_element(a.begin(),\
    \ a.end());\n    if (u > limit)\n        throw std::length_error(\"gcd value cap\"\
    );\n    std::vector<std::size_t> f(u + 1);\n    for (auto x : a) {\n        if\
    \ (!x)\n            throw std::invalid_argument(\"positive values\");\n      \
    \  ++f[x];\n    }\n    std::vector<std::uint32_t> best(u + 1);\n    for (unsigned\
    \ d = 1; d <= u; ++d) {\n        std::size_t c = 0;\n        for (unsigned j =\
    \ d; j <= u; j += d) {\n            c += f[j];\n            if (c >= k)\n    \
    \            break;\n        }\n        if (c >= k)\n            for (unsigned\
    \ j = d; j <= u; j += d)\n                best[j] = d;\n    }\n    std::vector<std::uint32_t>\
    \ out;\n    out.reserve(a.size());\n    for (auto x : a)\n        out.push_back(best[x]);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchoredSubsetGcdCeilings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredSubsetGcdCeilings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ anchored_subset_gcd_ceilings(std::span<const std::uint32_t> a,\n           \
    \                                                    std::size_t k, unsigned limit\
    \ = 1000000) {\n    if (!k || k > a.size() || limit > 10000000)\n        throw\
    \ std::invalid_argument(\"allowed k and sieve cap\");\n    auto u = *std::max_element(a.begin(),\
    \ a.end());\n    if (u > limit)\n        throw std::length_error(\"gcd value cap\"\
    );\n    std::vector<std::size_t> f(u + 1);\n    for (auto x : a) {\n        if\
    \ (!x)\n            throw std::invalid_argument(\"positive values\");\n      \
    \  ++f[x];\n    }\n    std::vector<std::uint32_t> best(u + 1);\n    for (unsigned\
    \ d = 1; d <= u; ++d) {\n        std::size_t c = 0;\n        for (unsigned j =\
    \ d; j <= u; j += d) {\n            c += f[j];\n            if (c >= k)\n    \
    \            break;\n        }\n        if (c >= k)\n            for (unsigned\
    \ j = d; j <= u; j += d)\n                best[j] = d;\n    }\n    std::vector<std::uint32_t>\
    \ out;\n    out.reserve(a.size());\n    for (auto x : a)\n        out.push_back(best[x]);\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AnchoredSubsetGcdCeilings.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AnchoredSubsetGcdCeilings.hpp
layout: document
title: "\u5404\u8981\u7D20\u3092\u5FC5\u305A\u542B\u3080K\u8981\u7D20\u90E8\u5206\u96C6\
  \u5408\u306E\u6700\u5927GCD\u3092\u4E00\u62EC\u3057\u3066\u6C42\u3081\u308B"
---

正整数列と $K$ が与えられる。添字ごとに、その添字を含む異なる $K$ 添字を選んだときの最大公約数を評価する。 各元添字について達成できる最大GCDを返す。

## API

`anchored_subset_gcd_ceilings(values,k,limit)`。$1\le K\le N$、値は正で既定100万以下。値域上限は明示的に変更可能（最大1000万）。重複値も添字が異なれば別個。

~~~cpp
#include "daily/algorithm/AnchoredSubsetGcdCeilings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{6,10,15}; assert((anchored_subset_gcd_ceilings(a,2)==std::vector<std::uint32_t>{3,5,5}));
}
~~~

## 正当性と計算量

整数 $d$ の倍数が $K$ 個以上あるとき、このうち固定した $a_i$ がその倍数なら残り $K-1$ 個を選べる。成立する $d$ を昇順にその倍数の答えへ書き、最後に最大値を残す。もし選んだ集合のGCDの方が大きければそれも同条件を満たすので、得た最大値は実際のGCDとして達成される。

最大値 $U$ に対して時間 $O(N+U\log U)$、空間 $O(N+U)$。
