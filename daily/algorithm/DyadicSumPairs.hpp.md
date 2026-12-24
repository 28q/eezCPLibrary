---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSumPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicSumPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicSumPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSumPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <iterator>\n#include <map>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nnamespace maximum_dyadic_sum_pairs_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_dyadic_sum_pairs_detail\n\ninline std::uint64_t maximum_dyadic_sum_pairs(std::span<const\
    \ std::uint32_t> p) {\n    using namespace maximum_dyadic_sum_pairs_detail;\n\
    \    check(p.size());\n    std::map<U, U> f;\n    for (U x : p) {\n        if\
    \ (!x)\n            throw std::invalid_argument(\"zero is not a positive item\"\
    );\n        ++f[x];\n    }\n    U pairs = 0;\n    while (!f.empty()) {\n     \
    \   auto it = std::prev(f.end());\n        const auto [x, c] = *it;\n        f.erase(it);\n\
    \        U s = 1;\n        while (s <= x)\n            s *= 2;\n        U y =\
    \ s - x;\n        if (y == x)\n            pairs += c / 2;\n        else {\n \
    \           auto jt = f.find(y);\n            if (jt != f.end()) {\n         \
    \       U b = std::min(c, jt->second);\n                pairs += b;\n        \
    \        jt->second -= b;\n                if (!jt->second)\n                \
    \    f.erase(jt);\n            }\n        }\n    }\n    return pairs;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicSumPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSumPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <iterator>\n#include <map>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nnamespace maximum_dyadic_sum_pairs_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_dyadic_sum_pairs_detail\n\ninline std::uint64_t maximum_dyadic_sum_pairs(std::span<const\
    \ std::uint32_t> p) {\n    using namespace maximum_dyadic_sum_pairs_detail;\n\
    \    check(p.size());\n    std::map<U, U> f;\n    for (U x : p) {\n        if\
    \ (!x)\n            throw std::invalid_argument(\"zero is not a positive item\"\
    );\n        ++f[x];\n    }\n    U pairs = 0;\n    while (!f.empty()) {\n     \
    \   auto it = std::prev(f.end());\n        const auto [x, c] = *it;\n        f.erase(it);\n\
    \        U s = 1;\n        while (s <= x)\n            s *= 2;\n        U y =\
    \ s - x;\n        if (y == x)\n            pairs += c / 2;\n        else {\n \
    \           auto jt = f.find(y);\n            if (jt != f.end()) {\n         \
    \       U b = std::min(c, jt->second);\n                pairs += b;\n        \
    \        jt->second -= b;\n                if (!jt->second)\n                \
    \    f.erase(jt);\n            }\n        }\n    }\n    return pairs;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicSumPairs.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicSumPairs.hpp
layout: document
title: "\u548C\u304C 2 \u306E\u51AA\u306B\u306A\u308B\u6B63\u6574\u6570\u30DA\u30A2\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

正整数から 2 要素ずつ取り、その和が 2 の冪であるペアのみを消せる。 可能な最大消去ペア数を求める。

## API

名前空間は `eez::daily`。`maximum_dyadic_sum_pairs(values)`。0 を含む場合は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DyadicSumPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_dyadic_sum_pairs(A{1,3,3,5})==2);
}
~~~

## 正当性と計算量

残る最大値 $x$ は $x$ より大きく $2x$ 以下の唯一の二冪との補数 $y$ としか組めない。$x\ne y$ なら、このペアを使わない最適解も $y$ の元の相手を $x$ に交換できる。$x=y$ は $x$ 同士を可能な限り組む。これをまとめて降順に行う。

要素数 $N$、異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
