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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementDistinctLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementDistinctLabels.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncrementDistinctLabels.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementDistinctLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_label_increment_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace distinct_label_increment_cost_detail\n\ninline std::uint64_t\
    \ distinct_label_increment_cost(std::span<const std::uint32_t> p) {\n    using\
    \ namespace distinct_label_increment_cost_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U next = 0,\
    \ cost = 0;\n    for (U x : a) {\n        U y = std::max(x, next);\n        cost\
    \ += y - x;\n        next = y + 1;\n    }\n    return cost;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementDistinctLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementDistinctLabels.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_label_increment_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace distinct_label_increment_cost_detail\n\ninline std::uint64_t\
    \ distinct_label_increment_cost(std::span<const std::uint32_t> p) {\n    using\
    \ namespace distinct_label_increment_cost_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U next = 0,\
    \ cost = 0;\n    for (U x : a) {\n        U y = std::max(x, next);\n        cost\
    \ += y - x;\n        next = y + 1;\n    }\n    return cost;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncrementDistinctLabels.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncrementDistinctLabels.hpp
layout: document
title: "\u5024\u3092\u5897\u3084\u3057\u3066\u3059\u3079\u3066\u7570\u306A\u308B\u6574\
  \u6570\u306B\u3059\u308B"
---

非負整数の多重集合に対して、各手で 1 要素を 1 増やす。 すべての値を相異ならせる最小手数を求める。

## API

名前空間は `eez::daily`。`distinct_label_increment_cost(values)`。操作後の値は 32 bit を超えてよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IncrementDistinctLabels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(distinct_label_increment_cost(A{1,1,1,3})==4);
}
~~~

## 正当性と計算量

元の値を昇順に並べると、最終値も同じ順に対応できる。交差した対応を交換しても各最終値は元の値以上のままであり、総増分は変わらない。順に元値と直前の最終値に 1 を加えた値の大きい方を選ぶと、全成分が可能な最小値になる。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
