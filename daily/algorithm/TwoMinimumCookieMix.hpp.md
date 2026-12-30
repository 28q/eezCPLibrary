---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCookieMix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMinimumCookieMix.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoMinimumCookieMix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCookieMix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_cookie_mixes_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_cookie_mixes_detail\ninline std::optional<std::uint64_t>\
    \ minimum_cookie_mixes(std::span<const std::uint32_t> p,\n                   \
    \                                      std::uint32_t threshold) {\n    using namespace\
    \ minimum_cookie_mixes_detail;\n\n    check(p.size());\n    std::vector<U> a;\n\
    \    for (auto x : p)\n        a.push_back(std::min(x, threshold));\n    auto\
    \ cmp = [](U x, U y) { return x > y; };\n    std::make_heap(a.begin(), a.end(),\
    \ cmp);\n    U moves = 0;\n    auto pop = [&]() {\n        std::pop_heap(a.begin(),\
    \ a.end(), cmp);\n        U x = a.back();\n        a.pop_back();\n        return\
    \ x;\n    };\n    while (!a.empty() && a.front() < threshold) {\n        if (a.size()\
    \ < 2)\n            return std::nullopt;\n        U x = pop(), y = pop();\n  \
    \      a.push_back(std::min<U>(threshold, x + 2 * y));\n        std::push_heap(a.begin(),\
    \ a.end(), cmp);\n        ++moves;\n    }\n    return moves;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMinimumCookieMix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCookieMix.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_cookie_mixes_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_cookie_mixes_detail\ninline std::optional<std::uint64_t>\
    \ minimum_cookie_mixes(std::span<const std::uint32_t> p,\n                   \
    \                                      std::uint32_t threshold) {\n    using namespace\
    \ minimum_cookie_mixes_detail;\n\n    check(p.size());\n    std::vector<U> a;\n\
    \    for (auto x : p)\n        a.push_back(std::min(x, threshold));\n    auto\
    \ cmp = [](U x, U y) { return x > y; };\n    std::make_heap(a.begin(), a.end(),\
    \ cmp);\n    U moves = 0;\n    auto pop = [&]() {\n        std::pop_heap(a.begin(),\
    \ a.end(), cmp);\n        U x = a.back();\n        a.pop_back();\n        return\
    \ x;\n    };\n    while (!a.empty() && a.front() < threshold) {\n        if (a.size()\
    \ < 2)\n            return std::nullopt;\n        U x = pop(), y = pop();\n  \
    \      a.push_back(std::min<U>(threshold, x + 2 * y));\n        std::push_heap(a.begin(),\
    \ a.end(), cmp);\n        ++moves;\n    }\n    return moves;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoMinimumCookieMix.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoMinimumCookieMix.hpp
layout: document
title: "\u6700\u5C0F\u4E8C\u5024\u3092\u91CD\u307F\u4ED8\u304D\u548C\u306B\u7F6E\u63DB\
  \u3057\u3066\u5168\u5024\u3092\u95BE\u5024\u4EE5\u4E0A\u306B\u3059\u308B\u6700\u5C11\
  \u56DE\u6570"
---

毎手もっとも小さい 2 値 $x\le y$ を選び、1 個の値 $x+2y$ に混ぜる。 全値が基準以上になるまでの手数または不可能を返す。

## API

名前空間は `eez::daily`。`minimum_cookie_mixes(values,threshold)`。基準は 32 bit。空の袋は条件を満たす。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoMinimumCookieMix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_cookie_mixes(A{1,2,3,9,10,12},7)==2);
}
~~~

## 正当性と計算量

同値のどれを選んでも得られる多重集合は同じで、進行は決定的。最小値が基準未満で 2 個未満なら不可能。基準以上の値どうしの大小は停止まで関係せず、基準で打ち切った値をヒープで扱えば桁あふれを防げる。

初期要素数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
