---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonPerformerChangeOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonPerformerChangeOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonPerformerChangeOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonPerformerChangeOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<int, std::vector<unsigned>>\ncommon_performer_change_order(std::span<const\
    \ std::uint64_t> masks) {\n  if (masks.size() > 18) {\n    throw std::length_error(\"\
    at most 18 routines\");\n  }\n  unsigned n = static_cast<unsigned>(masks.size());\n\
    \  if (!n) {\n    return {};\n  }\n  unsigned lim = 1u << n;\n  std::vector<int>\
    \ d(std::size_t(lim) * n, 1000000);\n  std::vector<unsigned char> par(d.size());\n\
    \  for (unsigned j = 0; j < n; ++j) {\n    d[(1u << j) * n + j] = 0;\n  }\n  for\
    \ (unsigned m = 1; m < lim; ++m) {\n    for (unsigned j = 0; j < n; ++j) {\n \
    \     if (m >> j & 1) {\n        for (unsigned k = 0; k < n; ++k) {\n        \
    \  if (!(m >> k & 1)) {\n            auto t = (m | (1u << k)) * n + k;\n     \
    \       auto c = d[m * n + j] + std::popcount(masks[j] & masks[k]);\n        \
    \    if (c < d[t]) {\n              d[t] = c;\n              par[t] = static_cast<unsigned\
    \ char>(j);\n            }\n          }\n        }\n      }\n    }\n  }\n  unsigned\
    \ m = lim - 1, j = 0;\n  for (unsigned i = 1; i < n; ++i) {\n    if (d[m * n +\
    \ i] < d[m * n + j]) {\n      j = i;\n    }\n  }\n  auto z = d[m * n + j];\n \
    \ std::vector<unsigned> order;\n  while (m) {\n    order.push_back(j);\n    auto\
    \ prev = par[m * n + j];\n    m ^= 1u << j;\n    j = prev;\n  }\n  std::reverse(order.begin(),\
    \ order.end());\n  return {z, std::move(order)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonPerformerChangeOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonPerformerChangeOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<int, std::vector<unsigned>>\ncommon_performer_change_order(std::span<const\
    \ std::uint64_t> masks) {\n  if (masks.size() > 18) {\n    throw std::length_error(\"\
    at most 18 routines\");\n  }\n  unsigned n = static_cast<unsigned>(masks.size());\n\
    \  if (!n) {\n    return {};\n  }\n  unsigned lim = 1u << n;\n  std::vector<int>\
    \ d(std::size_t(lim) * n, 1000000);\n  std::vector<unsigned char> par(d.size());\n\
    \  for (unsigned j = 0; j < n; ++j) {\n    d[(1u << j) * n + j] = 0;\n  }\n  for\
    \ (unsigned m = 1; m < lim; ++m) {\n    for (unsigned j = 0; j < n; ++j) {\n \
    \     if (m >> j & 1) {\n        for (unsigned k = 0; k < n; ++k) {\n        \
    \  if (!(m >> k & 1)) {\n            auto t = (m | (1u << k)) * n + k;\n     \
    \       auto c = d[m * n + j] + std::popcount(masks[j] & masks[k]);\n        \
    \    if (c < d[t]) {\n              d[t] = c;\n              par[t] = static_cast<unsigned\
    \ char>(j);\n            }\n          }\n        }\n      }\n    }\n  }\n  unsigned\
    \ m = lim - 1, j = 0;\n  for (unsigned i = 1; i < n; ++i) {\n    if (d[m * n +\
    \ i] < d[m * n + j]) {\n      j = i;\n    }\n  }\n  auto z = d[m * n + j];\n \
    \ std::vector<unsigned> order;\n  while (m) {\n    order.push_back(j);\n    auto\
    \ prev = par[m * n + j];\n    m ^= 1u << j;\n    j = prev;\n  }\n  std::reverse(order.begin(),\
    \ order.end());\n  return {z, std::move(order)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonPerformerChangeOrder.hpp
  requiredBy:
  - tests/multiset_expansion_41.cpp
  - tests/multiset_expansion_41_samples.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonPerformerChangeOrder.hpp
layout: document
title: "\u96C6\u5408\u5217\u306E\u9806\u5217\u3067\u96A3\u63A5\u4E8C\u96C6\u5408\u306E\
  \u7A4D\u96C6\u5408\u30B5\u30A4\u30BA\u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316"
---

各演目の出演者集合が与えられる。すべての演目をちょうど一度ずつ並べ、隣り合う両演目に出る人を一人一回ずつ数える。 早着替え総数の最小値と、達成する演目の順番を返す。

## API

<code>common_performer_change_order(masks)</code>。出演者64種類以下はビット集合、演目 $N\le18$。添字は0始まり。

~~~cpp
#include "daily/algorithm/CommonPerformerChangeOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> v{1,3,2};auto r=common_performer_change_order(v);assert(r.first==1 && r.second.size()==3);
}
~~~

## 正当性と計算量

二演目間の費用は出演者集合の共通部分の大きさ。使用した演目集合と最後の演目を固定すると、次の追加費用は最後の演目だけで決まる。

時間 $O(2^N N^2)$、空間 $O(2^N N)$。
