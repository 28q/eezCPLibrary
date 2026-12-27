---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCapacityGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMinimumCapacityGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoMinimumCapacityGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCapacityGroups.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::array<std::vector<std::size_t>,\
    \ 2>>\ntwo_minimum_capacity_groups(std::span<const std::uint32_t> a, std::uint64_t\
    \ x, std::uint64_t y) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    team count\");\n    std::vector<std::size_t> p(a.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    for (auto v : a)\n        if (!v)\n          \
    \  throw std::invalid_argument(\"positive capacity\");\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return a[i] > a[j]; });\n    std::array<std::uint64_t,\
    \ 2> goal{x, y};\n    for (unsigned first = 0; first < 2; ++first) {\n       \
    \ std::array<std::vector<std::size_t>, 2> g;\n        std::size_t at = 0;\n  \
    \      for (auto t : {first, first ^ 1U}) {\n            auto lo = at;\n     \
    \       while (at < p.size()) {\n                auto i = p[at++];\n         \
    \       if (std::uint64_t(at - lo) * a[i] >= goal[t]) {\n                    g[t].assign(p.begin()\
    \ + lo, p.begin() + at);\n                    break;\n                }\n    \
    \        }\n            if (g[t].empty())\n                break;\n        }\n\
    \        if (!g[0].empty() && !g[1].empty())\n            return g;\n    }\n \
    \   return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMinimumCapacityGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCapacityGroups.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::array<std::vector<std::size_t>,\
    \ 2>>\ntwo_minimum_capacity_groups(std::span<const std::uint32_t> a, std::uint64_t\
    \ x, std::uint64_t y) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    team count\");\n    std::vector<std::size_t> p(a.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    for (auto v : a)\n        if (!v)\n          \
    \  throw std::invalid_argument(\"positive capacity\");\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return a[i] > a[j]; });\n    std::array<std::uint64_t,\
    \ 2> goal{x, y};\n    for (unsigned first = 0; first < 2; ++first) {\n       \
    \ std::array<std::vector<std::size_t>, 2> g;\n        std::size_t at = 0;\n  \
    \      for (auto t : {first, first ^ 1U}) {\n            auto lo = at;\n     \
    \       while (at < p.size()) {\n                auto i = p[at++];\n         \
    \       if (std::uint64_t(at - lo) * a[i] >= goal[t]) {\n                    g[t].assign(p.begin()\
    \ + lo, p.begin() + at);\n                    break;\n                }\n    \
    \        }\n            if (g[t].empty())\n                break;\n        }\n\
    \        if (!g[0].empty() && !g[1].empty())\n            return g;\n    }\n \
    \   return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoMinimumCapacityGroups.hpp
  requiredBy:
  - tests/multiset_expansion_25_samples.cpp
  - tests/multiset_expansion_25.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoMinimumCapacityGroups.hpp
layout: document
title: "\u4EBA\u6570\u3068\u6700\u5C0F\u80FD\u529B\u306E\u7A4D\u304C\u5404\u81EA\u306E\
  \u76EE\u6A19\u3092\u6E80\u305F\u3059\u3001\u91CD\u306A\u3089\u306A\u3044\u4E8C\u30C1\
  \u30FC\u30E0\u3092\u69CB\u6210\u3059\u308B"
---

正の能力を持つ人を一人一チームまで割り当てる。各チームの能力は人数と最小個人能力の積。二つの別々の下限を両方満たす。 可能なら二つの非空チームの元添字を返す。使わない人を許す。

## API

`two_minimum_capacity_groups(capacities,x,y)`。32ビット能力、64ビット目標、人数100万以下。

~~~cpp
#include "daily/algorithm/TwoMinimumCapacityGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{10,4,4}; auto p=two_minimum_capacity_groups(a,8,8); assert(p && (*p)[0].size()+(*p)[1].size()==3);
}
~~~

## 正当性と計算量

能力を降順にする。ある実現解でチームの最小能力が大きい方を先に置くと、同じ人数の先頭二ブロックでも各下限を保てる。先のブロックはその下限を達成できる最小人数で打ち切ってよい。その分だけ次のブロックを強い人から始められる。二通りのチーム順を試す。

時間 $O(N\log N)$、空間 $O(N)$。
