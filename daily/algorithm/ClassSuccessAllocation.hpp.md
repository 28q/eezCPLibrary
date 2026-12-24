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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClassSuccessAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClassSuccessAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/ClassSuccessAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ClassSuccessAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace optimal_success_additions_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace optimal_success_additions_detail\ninline std::vector<std::uint32_t>\
    \ optimal_success_additions(std::span<const std::uint32_t> p,\n              \
    \                                              std::span<const std::uint32_t>\
    \ t,\n                                                            std::uint32_t\
    \ extra) {\n    using namespace optimal_success_additions_detail;\n\n    check(p.size());\n\
    \    check(t.size());\n    if (p.size() != t.size() || (p.empty() && extra))\n\
    \        throw std::invalid_argument(\"invalid class list\");\n    std::vector<std::size_t>\
    \ q;\n    std::vector<std::uint32_t> add(p.size());\n    for (std::size_t i =\
    \ 0; i < p.size(); ++i) {\n        if (!t[i] || p[i] > t[i])\n            throw\
    \ std::invalid_argument(\"invalid class ratio\");\n        if (U(t[i]) + extra\
    \ > 1000000)\n            throw std::length_error(\"ratio comparison bound\");\n\
    \        q.push_back(i);\n    }\n    auto cmp = [&](auto a, auto b) {\n      \
    \  U x = U(t[a]) + add[a], y = U(t[b]) + add[b], l = (t[a] - p[a]) * y * (y +\
    \ 1),\n          r = (t[b] - p[b]) * x * (x + 1);\n        return l != r ? l <\
    \ r : a > b;\n    };\n    std::make_heap(q.begin(), q.end(), cmp);\n    while\
    \ (extra--) {\n        std::pop_heap(q.begin(), q.end(), cmp);\n        ++add[q.back()];\n\
    \        std::push_heap(q.begin(), q.end(), cmp);\n    }\n    return add;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClassSuccessAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ClassSuccessAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace optimal_success_additions_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace optimal_success_additions_detail\ninline std::vector<std::uint32_t>\
    \ optimal_success_additions(std::span<const std::uint32_t> p,\n              \
    \                                              std::span<const std::uint32_t>\
    \ t,\n                                                            std::uint32_t\
    \ extra) {\n    using namespace optimal_success_additions_detail;\n\n    check(p.size());\n\
    \    check(t.size());\n    if (p.size() != t.size() || (p.empty() && extra))\n\
    \        throw std::invalid_argument(\"invalid class list\");\n    std::vector<std::size_t>\
    \ q;\n    std::vector<std::uint32_t> add(p.size());\n    for (std::size_t i =\
    \ 0; i < p.size(); ++i) {\n        if (!t[i] || p[i] > t[i])\n            throw\
    \ std::invalid_argument(\"invalid class ratio\");\n        if (U(t[i]) + extra\
    \ > 1000000)\n            throw std::length_error(\"ratio comparison bound\");\n\
    \        q.push_back(i);\n    }\n    auto cmp = [&](auto a, auto b) {\n      \
    \  U x = U(t[a]) + add[a], y = U(t[b]) + add[b], l = (t[a] - p[a]) * y * (y +\
    \ 1),\n          r = (t[b] - p[b]) * x * (x + 1);\n        return l != r ? l <\
    \ r : a > b;\n    };\n    std::make_heap(q.begin(), q.end(), cmp);\n    while\
    \ (extra--) {\n        std::pop_heap(q.begin(), q.end(), cmp);\n        ++add[q.back()];\n\
    \        std::push_heap(q.begin(), q.end(), cmp);\n    }\n    return add;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClassSuccessAllocation.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClassSuccessAllocation.hpp
layout: document
title: "\u8FFD\u52A0\u306E\u6210\u529F\u3092\u5404\u96C6\u56E3\u306B\u914D\u3063\u3066\
  \u6210\u529F\u7387\u306E\u5E73\u5747\u3092\u6700\u5927\u306B\u3059\u308B"
---

各集団の成功数と試行数がある。追加の 1 個を集団に配ると、その成功数と試行数がともに 1 増える。 指定個数を配る最適な追加数ベクトルを返す。

## API

名前空間は `eez::daily`。`optimal_success_additions(passed,total,extra)`。各試行数は正で成功数以上。空に正個追加は不可。各初期試行数と追加総数の和が $10^6$ 以下の入力を扱う（超過は `length_error`）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ClassSuccessAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto d=optimal_success_additions(A{1,2},A{2,2},2); assert((d==A{2,0}));
}
~~~

## 正当性と計算量

既存の失敗数 $f$ は変化しない。試行数 $t$ からもう 1 成功を得る利得は $f/(t(t+1))$ で、同じ集団では非増加。各段階で最大の限界利得を選ぶ貪欲は、同じ追加数で利得和が最大。整数の交差積だけで比較し、同率は小さい添字から割り当てる。

集団数 $N$、追加数 $E$ として時間 $O(N+E\log N)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
