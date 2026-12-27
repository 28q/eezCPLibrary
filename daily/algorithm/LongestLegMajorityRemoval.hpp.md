---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLegMajorityRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestLegMajorityRemoval.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestLegMajorityRemoval.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLegMajorityRemoval.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint32_t>>\nlongest_leg_majority_removal(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    using U = std::uint64_t;\n    if (a.empty())\n   \
    \     return std::nullopt;\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    leg count\");\n    std::vector<std::pair<unsigned, unsigned>> p(a.begin(), a.end());\n\
    \    std::sort(p.begin(), p.end());\n    std::vector<unsigned> cost;\n    U longer\
    \ = 0;\n    for (auto [l, c] : p) {\n        (void)l;\n        cost.push_back(c);\n\
    \        longer += c;\n    }\n    std::sort(cost.begin(), cost.end());\n    cost.erase(std::unique(cost.begin(),\
    \ cost.end()), cost.end());\n    std::vector<std::size_t> cnt(cost.size() + 1);\n\
    \    std::vector<U> sum(cost.size() + 1);\n    auto cheapest = [&](std::size_t\
    \ k) {\n        if (!k)\n            return U{0};\n        std::size_t at = 0;\n\
    \        U v = 0;\n        for (auto step = std::bit_floor(cost.size()); step;\
    \ step /= 2) {\n            auto n = at + step;\n            if (n < cnt.size()\
    \ && cnt[n] < k) {\n                k -= cnt[n];\n                v += sum[n];\n\
    \                at = n;\n            }\n        }\n        return v + U(k) *\
    \ cost[at];\n    };\n    std::pair<U, unsigned> best{std::numeric_limits<U>::max(),\
    \ 0};\n    for (std::size_t i = 0; i < p.size();) {\n        auto j = i;\n   \
    \     while (j < p.size() && p[j].first == p[i].first)\n            longer -=\
    \ p[j++].second;\n        auto keep = j - i - 1;\n        best = std::min(best,\
    \ std::pair{longer + cheapest(i > keep ? i - keep : 0), p[i].first});\n      \
    \  for (; i < j; ++i) {\n            auto c = p[i].second;\n            auto t\
    \ =\n                static_cast<std::size_t>(std::lower_bound(cost.begin(), cost.end(),\
    \ c) - cost.begin()) + 1;\n            for (; t < cnt.size(); t += t & -t) {\n\
    \                ++cnt[t];\n                sum[t] += c;\n            }\n    \
    \    }\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestLegMajorityRemoval.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLegMajorityRemoval.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint32_t>>\nlongest_leg_majority_removal(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    using U = std::uint64_t;\n    if (a.empty())\n   \
    \     return std::nullopt;\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    leg count\");\n    std::vector<std::pair<unsigned, unsigned>> p(a.begin(), a.end());\n\
    \    std::sort(p.begin(), p.end());\n    std::vector<unsigned> cost;\n    U longer\
    \ = 0;\n    for (auto [l, c] : p) {\n        (void)l;\n        cost.push_back(c);\n\
    \        longer += c;\n    }\n    std::sort(cost.begin(), cost.end());\n    cost.erase(std::unique(cost.begin(),\
    \ cost.end()), cost.end());\n    std::vector<std::size_t> cnt(cost.size() + 1);\n\
    \    std::vector<U> sum(cost.size() + 1);\n    auto cheapest = [&](std::size_t\
    \ k) {\n        if (!k)\n            return U{0};\n        std::size_t at = 0;\n\
    \        U v = 0;\n        for (auto step = std::bit_floor(cost.size()); step;\
    \ step /= 2) {\n            auto n = at + step;\n            if (n < cnt.size()\
    \ && cnt[n] < k) {\n                k -= cnt[n];\n                v += sum[n];\n\
    \                at = n;\n            }\n        }\n        return v + U(k) *\
    \ cost[at];\n    };\n    std::pair<U, unsigned> best{std::numeric_limits<U>::max(),\
    \ 0};\n    for (std::size_t i = 0; i < p.size();) {\n        auto j = i;\n   \
    \     while (j < p.size() && p[j].first == p[i].first)\n            longer -=\
    \ p[j++].second;\n        auto keep = j - i - 1;\n        best = std::min(best,\
    \ std::pair{longer + cheapest(i > keep ? i - keep : 0), p[i].first});\n      \
    \  for (; i < j; ++i) {\n            auto c = p[i].second;\n            auto t\
    \ =\n                static_cast<std::size_t>(std::lower_bound(cost.begin(), cost.end(),\
    \ c) - cost.begin()) + 1;\n            for (; t < cnt.size(); t += t & -t) {\n\
    \                ++cnt[t];\n                sum[t] += c;\n            }\n    \
    \    }\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestLegMajorityRemoval.hpp
  requiredBy:
  - tests/multiset_expansion_26_samples.cpp
  - tests/multiset_expansion_26.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestLegMajorityRemoval.hpp
layout: document
title: "\u6700\u9577\u306E\u811A\u304C\u5168\u4F53\u306E\u904E\u534A\u6570\u306B\u306A\
  \u308B\u3088\u3046\u3001\u811A\u3092\u53D6\u308A\u9664\u304F\u8CBB\u7528\u3092\u6700\
  \u5C0F\u306B\u3059\u308B"
---

各脚に長さと取り外し費用がある。少なくとも一本を残し、残した最長の長さを持つ脚が残存本数の半分を厳密に超えるようにする。 最小費用と達成する最長の長さを返し、空なら解なし。

## API

`longest_leg_majority_removal(legs)`。長さと費用は32ビット非負、100万本まで。

~~~cpp
#include "daily/algorithm/LongestLegMajorityRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,8},{2,5},{2,6},{3,4} }; assert(longest_leg_majority_removal(a)->first==4);
}
~~~

## 正当性と計算量

最長値を固定するとより長い脚は全て除く。同長は全て残すのが最適で、短いものから残せるのは同長本数より一つ少ない数まで。超過本数ぶんの安い脚を取り除く費用を、短い脚の費用順に件数・総額を管理するFenwick木で求める。

時間 $O(N\log N)$、空間 $O(N)$。
