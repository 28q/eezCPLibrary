---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTableTeamSeating.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctTableTeamSeating.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctTableTeamSeating.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTableTeamSeating.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<std::size_t>>>\n\
    distinct_table_team_seating(std::span<const unsigned> teams, std::span<const unsigned>\
    \ tables) {\n    using P = std::pair<unsigned, std::size_t>;\n    if (teams.size()\
    \ > 1000000 || tables.size() > 1000000)\n        throw std::length_error(\"dimension\"\
    );\n    std::uint64_t all = 0;\n    for (auto n : teams)\n        all += n;\n\
    \    if (all > 1000000)\n        throw std::length_error(\"guest count\");\n \
    \   std::priority_queue<P> q;\n    for (std::size_t j = 0; j < tables.size();\
    \ ++j)\n        if (tables[j])\n            q.emplace(tables[j], j);\n    std::vector<std::vector<std::size_t>>\
    \ ans;\n    for (auto n : teams) {\n        if (q.size() < n)\n            return\
    \ std::nullopt;\n        std::vector<P> back;\n        auto &row = ans.emplace_back();\n\
    \        for (unsigned k = 0; k < n; ++k) {\n            auto [c, j] = q.top();\n\
    \            q.pop();\n            row.push_back(j);\n            if (c > 1)\n\
    \                back.emplace_back(c - 1, j);\n        }\n        for (auto x\
    \ : back)\n            q.push(x);\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctTableTeamSeating.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctTableTeamSeating.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<std::size_t>>>\n\
    distinct_table_team_seating(std::span<const unsigned> teams, std::span<const unsigned>\
    \ tables) {\n    using P = std::pair<unsigned, std::size_t>;\n    if (teams.size()\
    \ > 1000000 || tables.size() > 1000000)\n        throw std::length_error(\"dimension\"\
    );\n    std::uint64_t all = 0;\n    for (auto n : teams)\n        all += n;\n\
    \    if (all > 1000000)\n        throw std::length_error(\"guest count\");\n \
    \   std::priority_queue<P> q;\n    for (std::size_t j = 0; j < tables.size();\
    \ ++j)\n        if (tables[j])\n            q.emplace(tables[j], j);\n    std::vector<std::vector<std::size_t>>\
    \ ans;\n    for (auto n : teams) {\n        if (q.size() < n)\n            return\
    \ std::nullopt;\n        std::vector<P> back;\n        auto &row = ans.emplace_back();\n\
    \        for (unsigned k = 0; k < n; ++k) {\n            auto [c, j] = q.top();\n\
    \            q.pop();\n            row.push_back(j);\n            if (c > 1)\n\
    \                back.emplace_back(c - 1, j);\n        }\n        for (auto x\
    \ : back)\n            q.push(x);\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctTableTeamSeating.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctTableTeamSeating.hpp
layout: document
title: "\u540C\u3058\u30C1\u30FC\u30E0\u306E\u53C2\u52A0\u8005\u3092\u5225\u3005\u306E\
  \u5353\u306B\u3064\u3051\u308B\u5E2D\u5272\u308A\u3092\u69CB\u6210\u3059\u308B"
---

各チームの人数と、各卓に座れる人数の上限が与えられる。同じチームから同じ卓には一人まで配置できる。 全員が座れるかを判定し、可能なら各チームが使う卓を返す。

## API

`distinct_table_team_seating(teams,tables)`。結果の卓番号は0始まり。チーム数、卓数、合計参加人数は各100万以下。

~~~cpp
#include "daily/algorithm/DistinctTableTeamSeating.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> a{2,2,1}, b{2,2,1}; auto z=distinct_table_team_seating(a,b); assert(z && (*z)[0].size()==2);
}
~~~

## 正当性と計算量

現在のチームは空きが最も多い卓から一席ずつ取ってよい。より少ない卓に座っていた場合、優先した卓に空席があれば移す。満席なら、優先卓の他チーム数の方が多いため一方だけに座っている他チームと交換できる。チーム単位で抜き出した卓を最後に一括で戻す。

人数合計 $S$、チーム数 $N$、卓数 $M$ で時間 $O(N+(S+M)\log(M+2))$、出力込み空間 $O(N+M+S)$。
