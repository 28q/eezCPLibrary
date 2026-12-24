---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctGroupSpread.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctGroupSpread.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctGroupSpread.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctGroupSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_distinct_group_spread_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_distinct_group_spread_detail\ninline std::optional<std::uint64_t>\
    \ minimum_distinct_group_spread(std::span<const std::uint32_t> a,\n          \
    \                                                        std::uint32_t k) {\n\
    \    using namespace minimum_distinct_group_spread_detail;\n\n    check(a.size());\n\
    \    if (a.size() > 16)\n        throw std::length_error(\"at most 16 items\"\
    );\n    if (!k)\n        return a.empty() ? std::optional<std::uint64_t>{0} :\
    \ std::optional<std::uint64_t>{};\n    if (k > a.size() || a.size() % k)\n   \
    \     return std::nullopt;\n    unsigned n = a.size(), full = (1u << n) - 1;\n\
    \    U bad = std::numeric_limits<U>::max();\n    std::vector<U> w(full + 1, bad),\
    \ dp(full + 1, bad);\n    dp[0] = 0;\n    for (unsigned m = 1; m <= full; ++m)\
    \ {\n        U lo = bad, hi = 0;\n        unsigned cnt = 0;\n        bool unique\
    \ = true;\n        for (unsigned i = 0; i < n; ++i)\n            if (m >> i &\
    \ 1) {\n                ++cnt;\n                lo = std::min<U>(lo, a[i]);\n\
    \                hi = std::max<U>(hi, a[i]);\n                for (unsigned j\
    \ = 0; j < i; ++j)\n                    if ((m >> j & 1) && a[i] == a[j])\n  \
    \                      unique = false;\n            }\n        if (unique && cnt\
    \ == n / k)\n            w[m] = hi - lo;\n    }\n    for (unsigned mask = 0; mask\
    \ < full; ++mask)\n        if (dp[mask] != bad) {\n            unsigned rest =\
    \ full ^ mask, pivot = rest & -rest;\n            for (unsigned t = rest; t; t\
    \ = (t - 1) & rest)\n                if ((t & pivot) && w[t] != bad)\n       \
    \             dp[mask | t] = std::min(dp[mask | t], dp[mask] + w[t]);\n      \
    \  }\n    if (dp[full] == bad)\n        return std::nullopt;\n    return dp[full];\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctGroupSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctGroupSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_distinct_group_spread_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_distinct_group_spread_detail\ninline std::optional<std::uint64_t>\
    \ minimum_distinct_group_spread(std::span<const std::uint32_t> a,\n          \
    \                                                        std::uint32_t k) {\n\
    \    using namespace minimum_distinct_group_spread_detail;\n\n    check(a.size());\n\
    \    if (a.size() > 16)\n        throw std::length_error(\"at most 16 items\"\
    );\n    if (!k)\n        return a.empty() ? std::optional<std::uint64_t>{0} :\
    \ std::optional<std::uint64_t>{};\n    if (k > a.size() || a.size() % k)\n   \
    \     return std::nullopt;\n    unsigned n = a.size(), full = (1u << n) - 1;\n\
    \    U bad = std::numeric_limits<U>::max();\n    std::vector<U> w(full + 1, bad),\
    \ dp(full + 1, bad);\n    dp[0] = 0;\n    for (unsigned m = 1; m <= full; ++m)\
    \ {\n        U lo = bad, hi = 0;\n        unsigned cnt = 0;\n        bool unique\
    \ = true;\n        for (unsigned i = 0; i < n; ++i)\n            if (m >> i &\
    \ 1) {\n                ++cnt;\n                lo = std::min<U>(lo, a[i]);\n\
    \                hi = std::max<U>(hi, a[i]);\n                for (unsigned j\
    \ = 0; j < i; ++j)\n                    if ((m >> j & 1) && a[i] == a[j])\n  \
    \                      unique = false;\n            }\n        if (unique && cnt\
    \ == n / k)\n            w[m] = hi - lo;\n    }\n    for (unsigned mask = 0; mask\
    \ < full; ++mask)\n        if (dp[mask] != bad) {\n            unsigned rest =\
    \ full ^ mask, pivot = rest & -rest;\n            for (unsigned t = rest; t; t\
    \ = (t - 1) & rest)\n                if ((t & pivot) && w[t] != bad)\n       \
    \             dp[mask | t] = std::min(dp[mask | t], dp[mask] + w[t]);\n      \
    \  }\n    if (dp[full] == bad)\n        return std::nullopt;\n    return dp[full];\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctGroupSpread.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctGroupSpread.hpp
layout: document
title: "\u7B49\u4EBA\u6570\u30FB\u540C\u5024\u306A\u3057\u306E\u73ED\u7DE8\u6210\u3067\
  \u73ED\u5185\u306E\u5E45\u5408\u8A08\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

多重集合を $K$ 個の非空・同人数の班に完全分割する。同一班の値はすべて相異なる。 各班の最大値と最小値の差の総和の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_distinct_group_spread(values,k)`。解なしなら `nullopt`、$K=0$ は空入力のときのみ値 0。上限 $N=16$ を超えれば `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DistinctGroupSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_distinct_group_spread(A{1,2,1,4},2)==4);
}
~~~

## 正当性と計算量

各個体の使用済みマスクに最小コストを記録する。規定人数で同一値を持たない部分集合だけを次の班として追加する。班の順は無関係なので、残る最小の未使用添字を次の班に含めても解は失われない。

要素数 $N$ として時間 $O(N^2 2^N+3^N)$、追加空間 $O(2^N)$。
