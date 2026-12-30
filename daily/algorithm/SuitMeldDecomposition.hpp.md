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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SuitMeldDecomposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuitMeldDecomposition.hpp
  bundledCode: "#line 2 \"daily/algorithm/SuitMeldDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SuitMeldDecomposition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace suit_melds_possible_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace suit_melds_possible_detail\n\
    \ninline bool suit_melds_possible(std::span<const std::uint32_t> a, bool pair\
    \ = false) {\n    using namespace suit_melds_possible_detail;\n    check(a.size());\n\
    \    auto solve = [&](std::size_t head) {\n        U x = 0, y = 0;\n        for\
    \ (std::size_t i = 0; i < a.size(); ++i) {\n            U c = a[i] - (i == head\
    \ ? 2u : 0u);\n            if (c < x + y)\n                return false;\n   \
    \         U z = (c - x - y) % 3;\n            x = y;\n            y = z;\n   \
    \     }\n        return x == 0 && y == 0;\n    };\n    if (!pair)\n        return\
    \ solve(a.size());\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if\
    \ (a[i] >= 2 && solve(i))\n            return true;\n    return false;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuitMeldDecomposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SuitMeldDecomposition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace suit_melds_possible_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace suit_melds_possible_detail\n\
    \ninline bool suit_melds_possible(std::span<const std::uint32_t> a, bool pair\
    \ = false) {\n    using namespace suit_melds_possible_detail;\n    check(a.size());\n\
    \    auto solve = [&](std::size_t head) {\n        U x = 0, y = 0;\n        for\
    \ (std::size_t i = 0; i < a.size(); ++i) {\n            U c = a[i] - (i == head\
    \ ? 2u : 0u);\n            if (c < x + y)\n                return false;\n   \
    \         U z = (c - x - y) % 3;\n            x = y;\n            y = z;\n   \
    \     }\n        return x == 0 && y == 0;\n    };\n    if (!pair)\n        return\
    \ solve(a.size());\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if\
    \ (a[i] >= 2 && solve(i))\n            return true;\n    return false;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SuitMeldDecomposition.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SuitMeldDecomposition.hpp
layout: document
title: "\u6574\u6570\u591A\u91CD\u96C6\u5408\u306E\u9023\u7D9A\u4E09\u5024\u30FB\u540C\
  \u5024\u4E09\u500B\u30FB\u540C\u5024\u4E8C\u500B\u3078\u306E\u5206\u5272\u5224\u5B9A"
---

数字ごとの枚数から、同数 3 枚または連続する数字 3 枚を何度でも取り除く。必要に応じて同数 2 枚をちょうど一度使う。 すべての牌を取り切れるか判定する。

## API

名前空間は `eez::daily`。`suit_melds_possible(counts,require_pair=false)`。1 種の数系列を扱い、同一数字の枚数に上限 4 の仮定はない。他の役や字牌を自動判定しない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SuitMeldDecomposition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(suit_melds_possible(A{2,3,1,1,1},true));
}
~~~

## 正当性と計算量

雀頭を使う場合はその数字をすべて試す。残りの最小数字で始まる順子が 3 本以上なら、同じ 9 牌を 3 組の刻子に変換できる。したがって余剰枚数の 3 での余りだけ新しい順子を始めれば十分であり、残りはその場で刻子にできる。先行 2 段で始めた順子の続きが払えない場合は不可能。

数字の種類数 $D$ として雀頭なしは時間 $O(D)$、ありは $O(D^2)$、追加空間はいずれも $O(1)$。
