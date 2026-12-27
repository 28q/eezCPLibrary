---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FactorialInventoryPayment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FactorialInventoryPayment.hpp
  bundledCode: "#line 2 \"daily/algorithm/FactorialInventoryPayment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FactorialInventoryPayment.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline bool factorial_inventory_payment(std::span<const\
    \ std::uint32_t> a, unsigned x) {\n    if (x > 1000000)\n        throw std::length_error(\"\
    factorial target\");\n    std::vector<std::size_t> cnt(x);\n    for (auto i :\
    \ a)\n        if (i < x)\n            ++cnt[i];\n    std::size_t carry = 0;\n\
    \    for (unsigned j = 0; j < x; ++j) {\n        auto t = cnt[j] + carry;\n  \
    \      if (t % (j + 1))\n            return false;\n        carry = t / (j + 1);\n\
    \    }\n    return true;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FactorialInventoryPayment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FactorialInventoryPayment.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline bool factorial_inventory_payment(std::span<const\
    \ std::uint32_t> a, unsigned x) {\n    if (x > 1000000)\n        throw std::length_error(\"\
    factorial target\");\n    std::vector<std::size_t> cnt(x);\n    for (auto i :\
    \ a)\n        if (i < x)\n            ++cnt[i];\n    std::size_t carry = 0;\n\
    \    for (unsigned j = 0; j < x; ++j) {\n        auto t = cnt[j] + carry;\n  \
    \      if (t % (j + 1))\n            return false;\n        carry = t / (j + 1);\n\
    \    }\n    return true;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FactorialInventoryPayment.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FactorialInventoryPayment.hpp
layout: document
title: "\u968E\u4E57\u984D\u9762\u306E\u5238\u306E\u7DCF\u984D\u304C\u6307\u5B9A\u3057\
  \u305F\u968E\u4E57\u306E\u500D\u6570\u304B\u3092\u5224\u5B9A\u3059\u308B"
---

券一枚の額面は、券に書かれた非負整数 $a$ の階乗。全券の総額が目標 $X!$ の倍数かを判定する。 判定結果を、大きな階乗を展開せず返す。

## API

`factorial_inventory_payment(labels,target)`。目標100万以下、ラベルは非負。$0!=1$ も扱う。

~~~cpp
#include "daily/algorithm/FactorialInventoryPayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,2,2}; assert(factorial_inventory_payment(a,3));
}
~~~

## 正当性と計算量

額面 $j!$ の券を $j+1$ 枚ずつ次の額面に交換する。$j<X$ の段で余りがあるなら、それより大きい全券が $(j+1)!$ の倍数なので消せない。全段を余り0で進めれば $X!$ の整数枚分だけが残る。

時間 $O(N+X)$、空間 $O(X)$。
