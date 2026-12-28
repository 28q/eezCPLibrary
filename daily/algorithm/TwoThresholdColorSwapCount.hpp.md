---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_35.cpp
    title: tests/multiset_expansion_35.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_35_samples.cpp
    title: tests/multiset_expansion_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThresholdColorSwapCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoThresholdColorSwapCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThresholdColorSwapCount.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\
    \n#include <map>\n#include <span>\n#line 10 \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t two_threshold_color_swap_count(std::span<const\
    \ std::pair<int, std::uint32_t>> a,\n                                        \
    \            std::uint64_t same, std::uint64_t diff) {\n    using U = std::uint64_t;\n\
    \    constexpr U mod = 1000000007;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"balls\");\n    int n = static_cast<int>(a.size());\n   \
    \ if (!n)\n        return 1;\n    UnionFind d(n);\n    std::map<int, int> m;\n\
    \    int g = 0, other = -1;\n    for (int i = 0; i < n; ++i) {\n        auto [t,\
    \ new_color] = m.emplace(a[i].first, i);\n        if (!new_color && a[i].second\
    \ < a[t->second].second)\n            t->second = i;\n        if (a[i].second\
    \ < a[g].second)\n            g = i;\n    }\n    for (auto [c, i] : m)\n     \
    \   if (c != a[g].first && (other < 0 || a[i].second < a[other].second))\n   \
    \         other = i;\n    for (int i = 0; i < n; ++i) {\n        int s = m.at(a[i].first),\
    \ t = a[i].first == a[g].first ? other : g;\n        if (U(a[i].second) + a[s].second\
    \ <= same)\n            d.merge(i, s);\n        if (t >= 0 && U(a[i].second) +\
    \ a[t].second <= diff)\n            d.merge(i, t);\n    }\n    std::map<std::pair<int,\
    \ int>, int> freq;\n    for (int i = 0; i < n; ++i)\n        ++freq[{d.leader(i),\
    \ a[i].first}];\n    std::vector<U> fac(n + 1, 1);\n    for (int i = 1; i <= n;\
    \ ++i)\n        fac[i] = fac[i - 1] * i % mod;\n    U z = 1, den = 1;\n    for\
    \ (int i = 0; i < n; ++i)\n        if (d.leader(i) == i)\n            z = z *\
    \ fac[d.size(i)] % mod;\n    for (auto [key, k] : freq) {\n        (void)key;\n\
    \        den = den * fac[k] % mod;\n    }\n    for (U k = mod - 2; k; k /= 2,\
    \ den = den * den % mod)\n        if (k % 2)\n            z = z * den % mod;\n\
    \    return static_cast<std::uint32_t>(z);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoThresholdColorSwapCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThresholdColorSwapCount.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint32_t two_threshold_color_swap_count(std::span<const\
    \ std::pair<int, std::uint32_t>> a,\n                                        \
    \            std::uint64_t same, std::uint64_t diff) {\n    using U = std::uint64_t;\n\
    \    constexpr U mod = 1000000007;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"balls\");\n    int n = static_cast<int>(a.size());\n   \
    \ if (!n)\n        return 1;\n    UnionFind d(n);\n    std::map<int, int> m;\n\
    \    int g = 0, other = -1;\n    for (int i = 0; i < n; ++i) {\n        auto [t,\
    \ new_color] = m.emplace(a[i].first, i);\n        if (!new_color && a[i].second\
    \ < a[t->second].second)\n            t->second = i;\n        if (a[i].second\
    \ < a[g].second)\n            g = i;\n    }\n    for (auto [c, i] : m)\n     \
    \   if (c != a[g].first && (other < 0 || a[i].second < a[other].second))\n   \
    \         other = i;\n    for (int i = 0; i < n; ++i) {\n        int s = m.at(a[i].first),\
    \ t = a[i].first == a[g].first ? other : g;\n        if (U(a[i].second) + a[s].second\
    \ <= same)\n            d.merge(i, s);\n        if (t >= 0 && U(a[i].second) +\
    \ a[t].second <= diff)\n            d.merge(i, t);\n    }\n    std::map<std::pair<int,\
    \ int>, int> freq;\n    for (int i = 0; i < n; ++i)\n        ++freq[{d.leader(i),\
    \ a[i].first}];\n    std::vector<U> fac(n + 1, 1);\n    for (int i = 1; i <= n;\
    \ ++i)\n        fac[i] = fac[i - 1] * i % mod;\n    U z = 1, den = 1;\n    for\
    \ (int i = 0; i < n; ++i)\n        if (d.leader(i) == i)\n            z = z *\
    \ fac[d.size(i)] % mod;\n    for (auto [key, k] : freq) {\n        (void)key;\n\
    \        den = den * fac[k] % mod;\n    }\n    for (U k = mod - 2; k; k /= 2,\
    \ den = den * den % mod)\n        if (k % 2)\n            z = z * den % mod;\n\
    \    return static_cast<std::uint32_t>(z);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoThresholdColorSwapCount.hpp
  requiredBy:
  - tests/multiset_expansion_35.cpp
  - tests/multiset_expansion_35_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoThresholdColorSwapCount.hpp
layout: document
title: "\u540C\u8272\u30FB\u7570\u8272\u3067\u91CD\u91CF\u306E\u95BE\u5024\u304C\u7570\
  \u306A\u308B\u4EA4\u63DB\u5F8C\u306E\u8272\u5217\u3092\u6570\u3048\u308B"
---

各玉の色と重さ、および同色と異色の重量和上限が与えられる。該当する二玉の位置を何回でも交換できる。 到達できる異なる色列数を法 $10^9+7$ で返す。

## API

`two_threshold_color_swap_count(balls,same,different)`。玉は (色,非負重量)。$N\le10^6$。

~~~cpp
#include "daily/algorithm/TwoThresholdColorSwapCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,std::uint32_t>> a{ {0,2},{1,1},{0,2} };assert(two_threshold_color_swap_count(a,0,3)==3);
}
~~~

## 正当性と計算量

交換可能な玉を辺で結ぶと成分内の任意置換ができる。同色辺はその色の最軽量の玉へ張るだけで十分。異色辺の両端は、それぞれの色と異なる最軽量玉へつながり、この二つの代表もつながる。各成分の多項係数を掛ける。

時間 $O(N\log N)$、空間 $O(N)$。
