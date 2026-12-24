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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMexProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementMexProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncrementMexProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMexProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace increment_mex_costs_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace increment_mex_costs_detail\n\ninline std::vector<std::optional<std::uint64_t>>\n\
    increment_mex_costs(std::span<const std::uint32_t> p) {\n    using namespace increment_mex_costs_detail;\n\
    \    check(p.size());\n    auto n = p.size();\n    if (n == std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"MEX output too large\");\n    std::vector<std::uint32_t>\
    \ f(n + 1);\n    for (auto x : p)\n        if (x <= n)\n            ++f[x];\n\
    \    std::vector<std::optional<std::uint64_t>> ans(n + 1);\n    std::vector<std::size_t>\
    \ extra;\n    U cost = 0;\n    for (std::size_t k = 0; k <= n; ++k) {\n      \
    \  ans[k] = cost + f[k];\n        if (k == n)\n            break;\n        if\
    \ (f[k]) {\n            for (std::uint32_t t = 1; t < f[k]; ++t)\n           \
    \     extra.push_back(k);\n        } else {\n            if (extra.empty())\n\
    \                break;\n            cost += k - extra.back();\n            extra.pop_back();\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementMexProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMexProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace increment_mex_costs_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace increment_mex_costs_detail\n\ninline std::vector<std::optional<std::uint64_t>>\n\
    increment_mex_costs(std::span<const std::uint32_t> p) {\n    using namespace increment_mex_costs_detail;\n\
    \    check(p.size());\n    auto n = p.size();\n    if (n == std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"MEX output too large\");\n    std::vector<std::uint32_t>\
    \ f(n + 1);\n    for (auto x : p)\n        if (x <= n)\n            ++f[x];\n\
    \    std::vector<std::optional<std::uint64_t>> ans(n + 1);\n    std::vector<std::size_t>\
    \ extra;\n    U cost = 0;\n    for (std::size_t k = 0; k <= n; ++k) {\n      \
    \  ans[k] = cost + f[k];\n        if (k == n)\n            break;\n        if\
    \ (f[k]) {\n            for (std::uint32_t t = 1; t < f[k]; ++t)\n           \
    \     extra.push_back(k);\n        } else {\n            if (extra.empty())\n\
    \                break;\n            cost += k - extra.back();\n            extra.pop_back();\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncrementMexProfile.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncrementMexProfile.hpp
layout: document
title: "\u5358\u4F4D\u52A0\u7B97\u3067\u5404 MEX \u306B\u3059\u308B\u6700\u5C0F\u624B\
  \u6570"
---

非負整数の多重集合 $P$ に対し、1 回で 1 要素を 1 増やす。 各 $k=0,\ldots,N$ を最小の欠けた非負整数にする最小手数を列挙する。

## API

名前空間は `eez::daily`。`increment_mex_costs(values)` は `vector<optional<uint64_t>>`。要素 $k$ が不可能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IncrementMexProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=increment_mex_costs(A{0,0,2}); assert(r[2]==2 && r[3]==1);
}
~~~

## 正当性と計算量

順に $0$ から $k-1$ をそろえる。元々存在する値は 1 個を予約する。足りない値はそれ未満で予約されていない最大の値を昇格させる。後のより大きな穴と交換しても損しないので、この割当で最適。MEX を $k$ に固定するときは、元から $k$ の全個体をさらに 1 回ずつ増やせばよい。

要素数 $N$ に対し時間・追加空間とも $O(N)$。
