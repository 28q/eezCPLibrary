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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPilePayment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPilePayment.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoPilePayment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPilePayment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace two_pile_payments_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace two_pile_payments_detail\ninline std::optional<std::uint64_t>\
    \ two_pile_payments(std::span<const std::uint32_t> p,\n                      \
    \                                std::uint32_t a, std::uint32_t b) {\n    using\
    \ namespace two_pile_payments_detail;\n\n    check(p.size());\n    if (p.size()\
    \ != 2)\n        return std::nullopt;\n    U s = U(p[0]) + p[1], v = U(a) + b;\n\
    \    if (!v)\n        return s ? std::optional<std::uint64_t>{} : std::optional<std::uint64_t>{0};\n\
    \    if (s % v)\n        return std::nullopt;\n    U t = s / v;\n    if (a < b)\n\
    \        std::swap(a, b);\n    if (U(p[0]) < t * b)\n        return std::nullopt;\n\
    \    U extra = U(p[0]) - t * b;\n    if (a == b) {\n        if (extra)\n     \
    \       return std::nullopt;\n    } else if (extra % (a - b) || extra / (a - b)\
    \ > t)\n        return std::nullopt;\n    return t;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPilePayment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPilePayment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace two_pile_payments_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace two_pile_payments_detail\ninline std::optional<std::uint64_t>\
    \ two_pile_payments(std::span<const std::uint32_t> p,\n                      \
    \                                std::uint32_t a, std::uint32_t b) {\n    using\
    \ namespace two_pile_payments_detail;\n\n    check(p.size());\n    if (p.size()\
    \ != 2)\n        return std::nullopt;\n    U s = U(p[0]) + p[1], v = U(a) + b;\n\
    \    if (!v)\n        return s ? std::optional<std::uint64_t>{} : std::optional<std::uint64_t>{0};\n\
    \    if (s % v)\n        return std::nullopt;\n    U t = s / v;\n    if (a < b)\n\
    \        std::swap(a, b);\n    if (U(p[0]) < t * b)\n        return std::nullopt;\n\
    \    U extra = U(p[0]) - t * b;\n    if (a == b) {\n        if (extra)\n     \
    \       return std::nullopt;\n    } else if (extra % (a - b) || extra / (a - b)\
    \ > t)\n        return std::nullopt;\n    return t;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoPilePayment.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoPilePayment.hpp
layout: document
title: "2 \u5C71\u304B\u3089\u7570\u306A\u308B\u984D\u3092\u540C\u6642\u306B\u6D88\
  \u8CBB\u3059\u308B"
---

2 山の残高 $P,Q$ と一手の消費額 $a,b$ がある。どちらの山から $a$ を取るかは手ごとに選べる。 両方を同時に使い切る手数または不可能を求める。

## API

名前空間は `eez::daily`。`two_pile_payments(piles,a,b)`。入力は長さ 2。片方の消費額は 0 でもよい。総消費 0 なら、空の 2 山のみ 0 手。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoPilePayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(two_pile_payments(A{3,6},1,2)==3);
}
~~~

## 正当性と計算量

全手数 $t$ は総額を $a+b$ で割って決まる。$a\ge b$ として第 1 の山から $a$ を取る回数を $u$ とすれば、消費は $tb+u(a-b)$。整数 $0\le u\le t$ の存在が必要十分。$a=b$ のときは両方の消費額は自動的に等しい。

時間・追加空間とも $O(1)$。
