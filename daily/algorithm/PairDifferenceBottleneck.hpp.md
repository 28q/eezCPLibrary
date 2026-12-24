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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairDifferenceBottleneck.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairDifferenceBottleneck.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairDifferenceBottleneck.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairDifferenceBottleneck.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_pair_difference_cap_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_pair_difference_cap_detail\ninline std::optional<std::uint64_t>\
    \ minimum_pair_difference_cap(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint32_t k) {\n    using\
    \ namespace minimum_pair_difference_cap_detail;\n\n    check(p.size());\n    if\
    \ (k > p.size() / 2)\n        return std::nullopt;\n    if (!k)\n        return\
    \ 0;\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    U lo = 0, hi = a.back() - a.front();\n    while (lo < hi) {\n\
    \        U m = (lo + hi) / 2, n = 0;\n        for (std::size_t i = 1; i < a.size();)\n\
    \            if (a[i] - a[i - 1] <= m) {\n                ++n;\n             \
    \   i += 2;\n            } else\n                ++i;\n        if (n >= k)\n \
    \           hi = m;\n        else\n            lo = m + 1;\n    }\n    return\
    \ lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairDifferenceBottleneck.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairDifferenceBottleneck.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_pair_difference_cap_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_pair_difference_cap_detail\ninline std::optional<std::uint64_t>\
    \ minimum_pair_difference_cap(std::span<const std::uint32_t> p,\n            \
    \                                                    std::uint32_t k) {\n    using\
    \ namespace minimum_pair_difference_cap_detail;\n\n    check(p.size());\n    if\
    \ (k > p.size() / 2)\n        return std::nullopt;\n    if (!k)\n        return\
    \ 0;\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.begin(),\
    \ a.end());\n    U lo = 0, hi = a.back() - a.front();\n    while (lo < hi) {\n\
    \        U m = (lo + hi) / 2, n = 0;\n        for (std::size_t i = 1; i < a.size();)\n\
    \            if (a[i] - a[i - 1] <= m) {\n                ++n;\n             \
    \   i += 2;\n            } else\n                ++i;\n        if (n >= k)\n \
    \           hi = m;\n        else\n            lo = m + 1;\n    }\n    return\
    \ lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairDifferenceBottleneck.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairDifferenceBottleneck.hpp
layout: document
title: "\u72EC\u7ACB\u306A K \u7D44\u3067\u5DEE\u306E\u6700\u5927\u5024\u3092\u6700\
  \u5C0F\u306B\u3059\u308B"
---

整数の多重集合から互いに重ならない $K$ 個の 2 要素組を作る。 各組内の絶対差の最大値を最小化する。

## API

名前空間は `eez::daily`。`minimum_pair_difference_cap(values,k)`。組めなければ `nullopt`。$K=0$ の値は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/PairDifferenceBottleneck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_pair_difference_cap(A{1,3,6,8,10},2)==2);
}
~~~

## 正当性と計算量

差の上限を仮定し整列する。残る最小値はその次と組めなければ誰とも組めない。組めるなら、この 2 個を組にしてよい。他の 2 相手と組んでいた場合、それらの差は最小側を使った元の組または次側を使った元の組の差以下となり組み直せる。この貪欲で最大組数が求まり、上限について二分探索する。

要素数 $N$、値の範囲幅 $V$ に対して時間 $O(N\log N+N\log V)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
