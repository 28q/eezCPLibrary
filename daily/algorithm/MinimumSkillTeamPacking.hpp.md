---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSkillTeamPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSkillTeamPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumSkillTeamPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSkillTeamPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_strong_teams_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_strong_teams_detail\n\ninline std::uint64_t maximum_strong_teams(std::span<const\
    \ std::uint32_t> p,\n                                          std::uint64_t threshold)\
    \ {\n    using namespace maximum_strong_teams_detail;\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.rbegin(),\
    \ a.rend());\n    U len = 0, teams = 0;\n    for (U x : a) {\n        ++len;\n\
    \        if (x * len >= threshold) {\n            ++teams;\n            len =\
    \ 0;\n        }\n    }\n    return teams;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSkillTeamPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSkillTeamPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_strong_teams_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_strong_teams_detail\n\ninline std::uint64_t maximum_strong_teams(std::span<const\
    \ std::uint32_t> p,\n                                          std::uint64_t threshold)\
    \ {\n    using namespace maximum_strong_teams_detail;\n    check(p.size());\n\
    \    std::vector<std::uint32_t> a(p.begin(), p.end());\n    std::sort(a.rbegin(),\
    \ a.rend());\n    U len = 0, teams = 0;\n    for (U x : a) {\n        ++len;\n\
    \        if (x * len >= threshold) {\n            ++teams;\n            len =\
    \ 0;\n        }\n    }\n    return teams;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumSkillTeamPacking.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumSkillTeamPacking.hpp
layout: document
title: "\u30B0\u30EB\u30FC\u30D7\u30B5\u30A4\u30BA\u3068\u6700\u5C0F\u5024\u306E\u7A4D\
  \u304C\u95BE\u5024\u4EE5\u4E0A\u3068\u306A\u308B\u30B0\u30EB\u30FC\u30D7\u6570\u6700\
  \u5927\u5316"
---

各人の技能と基準値 $T$ に対し、同じ人を二度使わず、人数と最低技能の積が $T$ 以上のチームを作る。 作れる非空チームの最大数を求める。

## API

名前空間は `eez::daily`。`maximum_strong_teams(skills,threshold)`。使わない人がいてよい。$T=0$ なら全員を単独にする。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MinimumSkillTeamPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_strong_teams(A{2,3,4,6},6)==2);
}
~~~

## 正当性と計算量

技能を降順に並べる。任意のチーム族の各チームを最低技能の降順に並べて、そのチームサイズ列の通りに強い側から割り当て直すと、各チームの最低技能は低下しない。従ってこの順で最も早く成立する時点で切ると、他の解の最初のチームより多くの人を消費しない。帰納的に最大となる。

人数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
