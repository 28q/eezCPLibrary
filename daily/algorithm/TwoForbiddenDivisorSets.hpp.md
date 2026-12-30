---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoForbiddenDivisorSets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoForbiddenDivisorSets.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoForbiddenDivisorSets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoForbiddenDivisorSets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <numeric>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> minimum_avoiding_set_maximum(std::uint32_t\
    \ x, std::uint32_t y,\n                                                      \
    \           std::uint32_t a, std::uint32_t b) {\n\n    if (!a || !b)\n       \
    \ throw std::invalid_argument(\"zero divisor\");\n    if ((a == 1 && x) || (b\
    \ == 1 && y))\n        return std::nullopt;\n    std::uint64_t s = std::uint64_t(x)\
    \ + y, l = std::uint64_t(a / std::gcd(a, b)) * b, lo = 0,\n                  hi\
    \ = 2 * s;\n    while (lo < hi) {\n        std::uint64_t m = (lo + hi) / 2;\n\
    \        if (m - m / a >= x && m - m / b >= y && m - m / l >= s)\n           \
    \ hi = m;\n        else\n            lo = m + 1;\n    }\n    return lo;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoForbiddenDivisorSets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoForbiddenDivisorSets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <numeric>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> minimum_avoiding_set_maximum(std::uint32_t\
    \ x, std::uint32_t y,\n                                                      \
    \           std::uint32_t a, std::uint32_t b) {\n\n    if (!a || !b)\n       \
    \ throw std::invalid_argument(\"zero divisor\");\n    if ((a == 1 && x) || (b\
    \ == 1 && y))\n        return std::nullopt;\n    std::uint64_t s = std::uint64_t(x)\
    \ + y, l = std::uint64_t(a / std::gcd(a, b)) * b, lo = 0,\n                  hi\
    \ = 2 * s;\n    while (lo < hi) {\n        std::uint64_t m = (lo + hi) / 2;\n\
    \        if (m - m / a >= x && m - m / b >= y && m - m / l >= s)\n           \
    \ hi = m;\n        else\n            lo = m + 1;\n    }\n    return lo;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoForbiddenDivisorSets.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoForbiddenDivisorSets.hpp
layout: document
title: "\u6307\u5B9A\u500D\u6570\u3092\u9664\u3044\u305F\u4E92\u3044\u306B\u91CD\u306A\
  \u3089\u306A\u3044\u4E8C\u96C6\u5408\u306E\u6700\u5927\u8981\u7D20\u306E\u6700\u5C0F\
  \u5316"
---

正整数を 2 袋に必要個数ずつ入れる。第 1 袋では $a$ の倍数、第 2 袋では $b$ の倍数を禁じ、同じ数は全体で 1 回まで。 使用する整数の最大値の最小を求める。

## API

名前空間は `eez::daily`。`minimum_avoiding_set_maximum(need_a,need_b,a,b)`。0 除数は `invalid_argument`。不可能は `nullopt`。両袋空なら 0。 引数はすべて `uint32_t`。

~~~cpp
#include "daily/algorithm/TwoForbiddenDivisorSets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimum_avoiding_set_maximum(2,2,2,3)==4);
}
~~~

## 正当性と計算量

最大値を $T$ と固定する。一方の袋に使える整数は $T-\lfloor T/a\rfloor$ 個、もう一方も同様。どちらかに使えるものは $T-\lfloor T/\operatorname{lcm}(a,b)\rfloor$ 個。2 袋だけなので両者個別の需要と合計需要を満たせば十分（片側専用を優先して残りは共有可能）。単調性で二分探索する。

必要個数の和 $S$ に対し二分探索 $O(\log S)$、ほか最大公約数に $O(\log\min(a,b))$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
