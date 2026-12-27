---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NestedQuotaGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedQuotaGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/NestedQuotaGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedQuotaGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::vector<std::size_t>>>\nnested_quota_groups(std::span<const\
    \ unsigned> sizes, std::span<const unsigned> caps) {\n    std::vector<std::size_t>\
    \ cnt(caps.size());\n    for (auto x : sizes) {\n        if (!x || x > caps.size())\n\
    \            throw std::invalid_argument(\"size in 1..K\");\n        ++cnt[x -\
    \ 1];\n    }\n    std::size_t total = 0, g = 0;\n    for (std::size_t k = caps.size();\
    \ k--;) {\n        total += cnt[k];\n        if (!caps[k]) {\n            if (total)\n\
    \                return std::nullopt;\n        } else\n            g = std::max(g,\
    \ total / caps[k] + (total % caps[k] != 0));\n    }\n    std::vector<std::vector<std::size_t>>\
    \ z(g);\n    std::vector<std::size_t> order(sizes.size());\n    std::iota(order.begin(),\
    \ order.end(), std::size_t{0});\n    std::sort(order.begin(), order.end(), [&](auto\
    \ a, auto b) { return sizes[a] > sizes[b]; });\n    for (std::size_t i = 0; i\
    \ < order.size(); ++i)\n        z[i % g].push_back(order[i]);\n    return z;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedQuotaGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NestedQuotaGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::vector<std::size_t>>>\nnested_quota_groups(std::span<const\
    \ unsigned> sizes, std::span<const unsigned> caps) {\n    std::vector<std::size_t>\
    \ cnt(caps.size());\n    for (auto x : sizes) {\n        if (!x || x > caps.size())\n\
    \            throw std::invalid_argument(\"size in 1..K\");\n        ++cnt[x -\
    \ 1];\n    }\n    std::size_t total = 0, g = 0;\n    for (std::size_t k = caps.size();\
    \ k--;) {\n        total += cnt[k];\n        if (!caps[k]) {\n            if (total)\n\
    \                return std::nullopt;\n        } else\n            g = std::max(g,\
    \ total / caps[k] + (total % caps[k] != 0));\n    }\n    std::vector<std::vector<std::size_t>>\
    \ z(g);\n    std::vector<std::size_t> order(sizes.size());\n    std::iota(order.begin(),\
    \ order.end(), std::size_t{0});\n    std::sort(order.begin(), order.end(), [&](auto\
    \ a, auto b) { return sizes[a] > sizes[b]; });\n    for (std::size_t i = 0; i\
    \ < order.size(); ++i)\n        z[i % g].push_back(order[i]);\n    return z;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NestedQuotaGroups.hpp
  requiredBy:
  - tests/multiset_expansion_22.cpp
  - tests/multiset_expansion_22_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NestedQuotaGroups.hpp
layout: document
title: "\u5404\u30B5\u30A4\u30BA\u4EE5\u4E0A\u306E\u54C1\u6570\u306B\u305D\u308C\u305E\
  \u308C\u4E0A\u9650\u304C\u3042\u308B\u7D44\u3078\u3001\u5168\u54C1\u3092\u6700\u5C11\
  \u7D44\u6570\u3067\u914D\u308B"
---

各品のサイズは $1,\ldots,K$。どの組も各 $t$ について、サイズ $t$ 以上の品を $c_t$ 個まで含められる。 必要な組数が最少となる元添字による組分けを返し、不可能なら解なし。

## API

`nested_quota_groups(sizes,caps)`。caps[t-1] はサイズ $t$ 以上の上限。上限が単調でなくてもよく、上限0は該当品を禁止する。

~~~cpp
#include "daily/algorithm/NestedQuotaGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{1,2,2,3}, cap{4,1,1}; assert(nested_quota_groups(a,cap)->size()==3);
}
~~~

## 正当性と計算量

各 $t$ について該当する品数を上限で割り上げた値が組数の下界。これらの最大値を $G$ とし、サイズの降順に $G$ 組を巡回して配ると、任意の接頭辞で各組の件数の差は高々1。したがって全ての上限を同時に満たす。

時間 $O(N\log N+K)$、空間 $O(N+K)$。
