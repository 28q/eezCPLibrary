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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredPileReduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquaredPileReduction.hpp
  bundledCode: "#line 2 \"daily/algorithm/SquaredPileReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredPileReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_squared_piles_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_squared_piles_detail\n\
    inline std::uint64_t minimum_squared_piles(std::span<const std::uint32_t> a, std::uint64_t\
    \ budget) {\n    using namespace minimum_squared_piles_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    U hi = *std::max_element(a.begin(),\
    \ a.end()), lo = 0;\n    auto cost = [&](U h) {\n        U s = 0;\n        for\
    \ (U x : a)\n            if (x > h)\n                s += x - h;\n        return\
    \ s;\n    };\n    if (cost(0) <= budget)\n        return 0;\n    while (lo + 1\
    \ < hi) {\n        U m = (lo + hi) / 2;\n        if (cost(m) <= budget)\n    \
    \        hi = m;\n        else\n            lo = m;\n    }\n    U spare = budget\
    \ - cost(hi), ans = 0;\n    for (U x : a) {\n        U y = std::min(x, hi);\n\
    \        if (y == hi && spare) {\n            --spare;\n            --y;\n   \
    \     }\n        U v = y * y;\n        if (v > std::numeric_limits<U>::max() -\
    \ ans)\n            throw std::overflow_error(\"square sum overflow\");\n    \
    \    ans += v;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquaredPileReduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredPileReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_squared_piles_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_squared_piles_detail\n\
    inline std::uint64_t minimum_squared_piles(std::span<const std::uint32_t> a, std::uint64_t\
    \ budget) {\n    using namespace minimum_squared_piles_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return 0;\n    U hi = *std::max_element(a.begin(),\
    \ a.end()), lo = 0;\n    auto cost = [&](U h) {\n        U s = 0;\n        for\
    \ (U x : a)\n            if (x > h)\n                s += x - h;\n        return\
    \ s;\n    };\n    if (cost(0) <= budget)\n        return 0;\n    while (lo + 1\
    \ < hi) {\n        U m = (lo + hi) / 2;\n        if (cost(m) <= budget)\n    \
    \        hi = m;\n        else\n            lo = m;\n    }\n    U spare = budget\
    \ - cost(hi), ans = 0;\n    for (U x : a) {\n        U y = std::min(x, hi);\n\
    \        if (y == hi && spare) {\n            --spare;\n            --y;\n   \
    \     }\n        U v = y * y;\n        if (v > std::numeric_limits<U>::max() -\
    \ ans)\n            throw std::overflow_error(\"square sum overflow\");\n    \
    \    ans += v;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquaredPileReduction.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquaredPileReduction.hpp
layout: document
title: "\u5358\u4F4D\u6E1B\u7B97\u306E\u4E88\u7B97\u5185\u3067\u4E8C\u4E57\u548C\u3092\
  \u6700\u5C0F\u306B\u3059\u308B"
---

各手で正の山一つから 1 を取り去る。使える手数は $B$ 以下である。 残高の二乗和の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_squared_piles(piles,budget)`。結果が `uint64_t` に収まらなければ `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SquaredPileReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_squared_piles(A{5,3},3)==13);
}
~~~

## 正当性と計算量

値 $x>0$ を一つ減らす利得は $2x-1$。大きい値から順に天井を下げるのが最適。全山を $h$ 以下にする費用を調べ、予算で実現できる最小の整数天井を二分探索する。残った回数だけ天井上の山をさらに 1 ずつ減らす。

山数 $N$、最大値 $M$ として時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
