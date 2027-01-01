---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncumbentStreakChampion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncumbentStreakChampion.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncumbentStreakChampion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncumbentStreakChampion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::size_t, std::uint64_t>\
    \ incumbent_streak_champion(std::span<const std::int64_t> a,\n               \
    \                                                        std::uint64_t k) {\n\
    \    if (a.size() < 2 || a.size() > 1000000 || !k || k > 1000000000000000000ULL)\n\
    \        throw std::invalid_argument(\"match size\");\n    std::size_t who = 0;\n\
    \    std::uint64_t s = 0;\n    for (std::size_t i = 1; i < a.size(); ++i) {\n\
    \        if (a[i] > a[who]) {\n            who = i;\n            s = 0;\n    \
    \    }\n        if (++s == k)\n            return {who, i};\n    }\n    return\
    \ {who, a.size() - 1 + k - s};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncumbentStreakChampion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncumbentStreakChampion.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::size_t, std::uint64_t>\
    \ incumbent_streak_champion(std::span<const std::int64_t> a,\n               \
    \                                                        std::uint64_t k) {\n\
    \    if (a.size() < 2 || a.size() > 1000000 || !k || k > 1000000000000000000ULL)\n\
    \        throw std::invalid_argument(\"match size\");\n    std::size_t who = 0;\n\
    \    std::uint64_t s = 0;\n    for (std::size_t i = 1; i < a.size(); ++i) {\n\
    \        if (a[i] > a[who]) {\n            who = i;\n            s = 0;\n    \
    \    }\n        if (++s == k)\n            return {who, i};\n    }\n    return\
    \ {who, a.size() - 1 + k - s};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncumbentStreakChampion.hpp
  requiredBy:
  - tests/multiset_expansion_33.cpp
  - tests/multiset_expansion_33_samples.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncumbentStreakChampion.hpp
layout: document
title: "\u5148\u982D\u4E8C\u5024\u306E\u6700\u5927\u3092\u5148\u982D\u3001\u6700\u5C0F\
  \u3092\u672B\u5C3E\u306B\u7F6E\u304F\u64CD\u4F5C\u306E\u9023\u7D9A\u52DD\u5229\u56DE\
  \u6570"
---

先頭二人が勝負し、強い人が先頭に残り、負けた人は末尾へ移る。同点なら先頭が勝つ。 最初に連続 $K$ 勝する人の元番号と、そこまでの試合数を返す。

## API

`incumbent_streak_champion(strength,k)`。2〜100万人、$1\le K\le10^{18}$。

~~~cpp
#include "daily/algorithm/IncumbentStreakChampion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{2,1,4,3};auto z=incumbent_streak_champion(a,3);assert(z.first==2 && z.second==4);
}
~~~

## 正当性と計算量

最初の一巡の間は、初期列順の未出場者と現勝者だけを比較する。一巡後は全体の最大者が先頭にいて、同点でも勝つ。以後は残る連勝数をまとめて足せる。

時間 $O(N)$、空間 $O(1)$。
