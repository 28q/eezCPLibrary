---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CouponDecrementEqualization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CouponDecrementEqualization.hpp
  bundledCode: "#line 2 \"daily/algorithm/CouponDecrementEqualization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CouponDecrementEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace equalize_with_125_decrements_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace equalize_with_125_decrements_detail\n\
    inline std::uint64_t equalize_with_125_decrements(std::span<const std::uint32_t>\
    \ a) {\n    using namespace equalize_with_125_decrements_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    U m = *std::min_element(a.begin(),\
    \ a.end()), best = std::numeric_limits<U>::max();\n    for (U v = 0; v < 5; ++v)\
    \ {\n        U cur = 0;\n        for (U x : a) {\n            U d = x - m + v;\n\
    \            cur += d / 5 + (d % 5) / 2 + (d % 5) % 2;\n        }\n        best\
    \ = std::min(best, cur);\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CouponDecrementEqualization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CouponDecrementEqualization.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace equalize_with_125_decrements_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace equalize_with_125_decrements_detail\n\
    inline std::uint64_t equalize_with_125_decrements(std::span<const std::uint32_t>\
    \ a) {\n    using namespace equalize_with_125_decrements_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    U m = *std::min_element(a.begin(),\
    \ a.end()), best = std::numeric_limits<U>::max();\n    for (U v = 0; v < 5; ++v)\
    \ {\n        U cur = 0;\n        for (U x : a) {\n            U d = x - m + v;\n\
    \            cur += d / 5 + (d % 5) / 2 + (d % 5) % 2;\n        }\n        best\
    \ = std::min(best, cur);\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CouponDecrementEqualization.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CouponDecrementEqualization.hpp
layout: document
title: "1\u30FB2\u30FB5 \u306E\u5F15\u304D\u7B97\u3067\u5168\u5024\u3092\u305D\u308D\
  \u3048\u308B"
---

一手で 1 要素から 1、2、5 のいずれかを引く。整数は負になってもよい。 全値を等しくする最小手数を求める。

## API

名前空間は `eez::daily`。`equalize_with_125_decrements(values)`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CouponDecrementEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(equalize_with_125_decrements(A{1,5,5})==3);
}
~~~

## 正当性と計算量

差 $d$ は 5 を最大限、残りに 2 を最大限使えば最少枚数で表現できる（5 未満の剰余を確認し、$d+5$ の最適コストは $d$ より 1 多い）。目標値を元の最小値より 5 以上下に置いた解は、目標を 5 上げれば各要素 1 手ずつ改善。従って 5 通りのみ調べる。

要素数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
