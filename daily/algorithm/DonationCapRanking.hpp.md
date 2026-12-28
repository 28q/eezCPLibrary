---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DonationCapRanking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DonationCapRanking.hpp
  bundledCode: "#line 2 \"daily/algorithm/DonationCapRanking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DonationCapRanking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DonationCapPlan {\n    std::size_t\
    \ rank;\n    std::vector<std::pair<std::size_t, std::uint64_t>> transfers;\n};\n\
    inline DonationCapPlan\ndonation_cap_ranking(std::uint64_t own, std::span<const\
    \ std::pair<std::uint64_t, std::uint64_t>> opponents) {\n    using U = std::uint64_t;\n\
    \    using T = std::pair<U, std::size_t>;\n    if (own > 1000000000000000000ULL)\n\
    \        throw std::out_of_range(\"own score\");\n    auto n = opponents.size();\n\
    \    std::vector<std::size_t> p(n);\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        auto [s, c] = opponents[i];\n        if (s > c || c > 1000000000000000000ULL)\n\
    \            throw std::invalid_argument(\"score range\");\n        p[i] = i;\n\
    \    }\n    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return opponents[i].first\
    \ > opponents[j].first; });\n    std::priority_queue<T, std::vector<T>, std::greater<>>\
    \ q;\n    std::size_t j = 0, best = n + 1, take = 0;\n    std::vector<std::pair<std::size_t,\
    \ U>> trace;\n    for (;;) {\n        while (j < n && opponents[p[j]].first >\
    \ own) {\n            auto i = p[j++];\n            q.emplace(opponents[i].second\
    \ - opponents[i].first + 1, i);\n        }\n        if (q.size() + 1 < best) {\n\
    \            best = q.size() + 1;\n            take = trace.size();\n        }\n\
    \        if (q.empty() || q.top().first > own)\n            break;\n        auto\
    \ [c, i] = q.top();\n        q.pop();\n        own -= c;\n        trace.emplace_back(i,\
    \ c);\n    }\n    trace.resize(take);\n    return {best, trace};\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DonationCapRanking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DonationCapRanking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct DonationCapPlan {\n    std::size_t\
    \ rank;\n    std::vector<std::pair<std::size_t, std::uint64_t>> transfers;\n};\n\
    inline DonationCapPlan\ndonation_cap_ranking(std::uint64_t own, std::span<const\
    \ std::pair<std::uint64_t, std::uint64_t>> opponents) {\n    using U = std::uint64_t;\n\
    \    using T = std::pair<U, std::size_t>;\n    if (own > 1000000000000000000ULL)\n\
    \        throw std::out_of_range(\"own score\");\n    auto n = opponents.size();\n\
    \    std::vector<std::size_t> p(n);\n    for (std::size_t i = 0; i < n; ++i) {\n\
    \        auto [s, c] = opponents[i];\n        if (s > c || c > 1000000000000000000ULL)\n\
    \            throw std::invalid_argument(\"score range\");\n        p[i] = i;\n\
    \    }\n    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return opponents[i].first\
    \ > opponents[j].first; });\n    std::priority_queue<T, std::vector<T>, std::greater<>>\
    \ q;\n    std::size_t j = 0, best = n + 1, take = 0;\n    std::vector<std::pair<std::size_t,\
    \ U>> trace;\n    for (;;) {\n        while (j < n && opponents[p[j]].first >\
    \ own) {\n            auto i = p[j++];\n            q.emplace(opponents[i].second\
    \ - opponents[i].first + 1, i);\n        }\n        if (q.size() + 1 < best) {\n\
    \            best = q.size() + 1;\n            take = trace.size();\n        }\n\
    \        if (q.empty() || q.top().first > own)\n            break;\n        auto\
    \ [c, i] = q.top();\n        q.pop();\n        own -= c;\n        trace.emplace_back(i,\
    \ c);\n    }\n    trace.resize(take);\n    return {best, trace};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DonationCapRanking.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DonationCapRanking.hpp
layout: document
title: "\u81EA\u5206\u306E\u5F97\u70B9\u3092\u6E21\u3057\u3066\u76F8\u624B\u304C\u4E0A\
  \u9650\u3092\u8D85\u3048\u308B\u3068\u9664\u5916\u3055\u308C\u308B\u9806\u4F4D\u8868\
  \u3067\u3001\u6700\u9AD8\u9806\u4F4D\u3092\u6C42\u3081\u308B"
---

自分と相手の得点が与えられる。自分の得点を相手へ分けてよい。相手の得点が個別上限を超えると順位表から除外される。同点は上位に数えない。 到達可能な最高順位と、その順位を実現する相手への移転額を返す。

## API

`donation_cap_ranking(own,opponents)`。相手は(得点,上限)で各値 $10^{18}$ 以下。相手を半端に増やす操作は不要。

~~~cpp
#include "daily/algorithm/DonationCapRanking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint64_t>>p{ {6,6},{9,9} };auto z=donation_cap_ranking(5,p);assert(z.rank==1);
}
~~~

## 正当性と計算量

除外には「上限−現在得点+1」の移転が必要。一局面では自分より上位にいる相手のうち除外費用の最小の人から試してよい。より高い費用を先に使うより残点が減らず、同数の相手を消せる。後で上位に入る相手の先払いはその時まで遅らせられる。残点が減るたび、新たに上位になった相手をヒープに加えながら各時点の順位を比べる。

時間 $O(N\log N)$、空間 $O(N)$。
