---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedSkillRoster.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominatedSkillRoster.hpp
  bundledCode: "#line 2 \"daily/algorithm/DominatedSkillRoster.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedSkillRoster.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t, std::vector<std::size_t>>\n\
    dominated_skill_roster(std::span<const std::pair<std::uint64_t, std::uint32_t>>\
    \ a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"roster\");\n    std::map<U, unsigned> f;\n    for (auto\
    \ i : a)\n        ++f[i.first];\n    std::vector<U> d;\n    for (auto [x, k] :\
    \ f)\n        if (k > 1)\n            d.push_back(x);\n    U score = 0;\n    std::vector<std::size_t>\
    \ z;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if (std::any_of(d.begin(),\
    \ d.end(), [&](auto m) { return !(a[i].first & ~m); })) {\n            z.push_back(i);\n\
    \            score += a[i].second;\n        }\n    return {score, std::move(z)};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominatedSkillRoster.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedSkillRoster.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t, std::vector<std::size_t>>\n\
    dominated_skill_roster(std::span<const std::pair<std::uint64_t, std::uint32_t>>\
    \ a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"roster\");\n    std::map<U, unsigned> f;\n    for (auto\
    \ i : a)\n        ++f[i.first];\n    std::vector<U> d;\n    for (auto [x, k] :\
    \ f)\n        if (k > 1)\n            d.push_back(x);\n    U score = 0;\n    std::vector<std::size_t>\
    \ z;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        if (std::any_of(d.begin(),\
    \ d.end(), [&](auto m) { return !(a[i].first & ~m); })) {\n            z.push_back(i);\n\
    \            score += a[i].second;\n        }\n    return {score, std::move(z)};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DominatedSkillRoster.hpp
  requiredBy:
  - tests/multiset_expansion_37_samples.cpp
  - tests/multiset_expansion_37.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DominatedSkillRoster.hpp
layout: document
title: "\u5404\u96C6\u5408\u304C\u4ED6\u306E\u9078\u629E\u96C6\u5408\u306B\u542B\u307E\
  \u308C\u308B\u975E\u8CA0\u91CD\u307F\u90E8\u5206\u96C6\u5408\u306E\u6700\u5927\u548C"
---

各人に64種類以内の技能集合と非負得点がある。本人以外の班員がその技能をすべて持つことを全員に要求する。 条件を満たす全ての班に含まれ得る人の添字と、その全員を採用した最大得点を返す。

## API

`dominated_skill_roster(people)`。各人は(技能マスク,非負32ビット得点)。$N\le10^6$。空班の点は0。

~~~cpp
#include "daily/algorithm/DominatedSkillRoster.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint32_t>>a{ {3,4},{3,5},{2,1},{8,10} };assert(dominated_skill_roster(a).first==10);
}
~~~

## 正当性と計算量

包含先をたどると、有限集合なので最終的に二人以上に共通する同一マスクへ着く。逆にこのようなマスクの部分集合なら、重複マスクの二人を含む班に全員入れられる。得点非負ゆえ全採用でよい。

異なる重複マスク数 $D$ に対して時間 $O(N(\log N+D))$、空間 $O(N)$。
