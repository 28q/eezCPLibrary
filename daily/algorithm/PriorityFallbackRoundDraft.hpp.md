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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityFallbackRoundDraft.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityFallbackRoundDraft.hpp
  bundledCode: "#line 2 \"daily/algorithm/PriorityFallbackRoundDraft.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityFallbackRoundDraft.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::vector<std::size_t>>\npriority_fallback_round_draft(std::size_t\
    \ players, const std::vector<std::vector<std::size_t>> &preferences,\n       \
    \                       std::size_t rounds) {\n    auto n = preferences.size();\n\
    \    if (n && rounds > players / n)\n        throw std::invalid_argument(\"insufficient\
    \ players\");\n    for (const auto &v : preferences)\n        for (auto p : v)\n\
    \            if (p >= players)\n                throw std::out_of_range(\"draft\
    \ id\");\n    std::vector<std::vector<std::size_t>> z(n);\n    if (!n || !rounds)\n\
    \        return z;\n    std::vector<bool> taken(players);\n    std::vector<std::size_t>\
    \ pos(n);\n    std::size_t pub = 0;\n    for (std::size_t r = 0; r < rounds; ++r)\n\
    \        for (std::size_t i = 0; i < n; ++i) {\n            const auto &v = preferences[i];\n\
    \            auto &j = pos[i];\n            while (j < v.size() && taken[v[j]])\n\
    \                ++j;\n            std::size_t pick;\n            if (j < v.size())\n\
    \                pick = v[j++];\n            else {\n                while (taken[pub])\n\
    \                    ++pub;\n                pick = pub++;\n            }\n  \
    \          taken[pick] = true;\n            z[i].push_back(pick);\n        }\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityFallbackRoundDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityFallbackRoundDraft.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::vector<std::size_t>>\npriority_fallback_round_draft(std::size_t\
    \ players, const std::vector<std::vector<std::size_t>> &preferences,\n       \
    \                       std::size_t rounds) {\n    auto n = preferences.size();\n\
    \    if (n && rounds > players / n)\n        throw std::invalid_argument(\"insufficient\
    \ players\");\n    for (const auto &v : preferences)\n        for (auto p : v)\n\
    \            if (p >= players)\n                throw std::out_of_range(\"draft\
    \ id\");\n    std::vector<std::vector<std::size_t>> z(n);\n    if (!n || !rounds)\n\
    \        return z;\n    std::vector<bool> taken(players);\n    std::vector<std::size_t>\
    \ pos(n);\n    std::size_t pub = 0;\n    for (std::size_t r = 0; r < rounds; ++r)\n\
    \        for (std::size_t i = 0; i < n; ++i) {\n            const auto &v = preferences[i];\n\
    \            auto &j = pos[i];\n            while (j < v.size() && taken[v[j]])\n\
    \                ++j;\n            std::size_t pick;\n            if (j < v.size())\n\
    \                pick = v[j++];\n            else {\n                while (taken[pub])\n\
    \                    ++pub;\n                pick = pub++;\n            }\n  \
    \          taken[pick] = true;\n            z[i].push_back(pick);\n        }\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PriorityFallbackRoundDraft.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityFallbackRoundDraft.hpp
layout: document
title: "\u500B\u5225\u306E\u5E0C\u671B\u30EA\u30B9\u30C8\u3092\u512A\u5148\u3059\u308B\
  \u5DE1\u56DE\u30C9\u30E9\u30D5\u30C8\u306E\u5404\u30C1\u30FC\u30E0\u306E\u7372\u5F97\
  \u9806\u3092\u6C42\u3081\u308B"
---

全員で共有する公開順位と各チームの希望順がある。各巡で全チームが一人ずつ、希望の最上位の未獲得者、いなければ公開順位最上位の未獲得者を選ぶ。 指名終了時の各チームの選手番号列を取得順に返す。

## API

`priority_fallback_round_draft(players,preferences,rounds)`。選手番号0からが公開順位。総指名数が選手数を超える場合や番号範囲外は不正入力。

~~~cpp
#include "daily/algorithm/PriorityFallbackRoundDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>>p{ {1,2},{1} };auto z=priority_fallback_round_draft(4,p,2);assert((z[0]==std::vector<std::size_t>{1,2}));
}
~~~

## 正当性と計算量

既に指名された選手は以後戻らない。各チームの希望列と公開順位のそれぞれで読み取り位置を保存して、選ばれた候補を一度ずつ飛ばす。

選手数 $P$、チーム数 $N$、希望列の総長 $L$、巡数 $R$ に対して時間 $O(P+N+L+NR)$、空間 $O(P+N+NR)$。
