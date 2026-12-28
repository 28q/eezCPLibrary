---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SchoolTeamSizeScoreProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SchoolTeamSizeScoreProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/SchoolTeamSizeScoreProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SchoolTeamSizeScoreProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\n\
    school_team_size_score_profile(std::span<const std::pair<int, std::uint32_t>>\
    \ a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"students\");\n    std::map<int, std::vector<U>> g;\n   \
    \ for (auto [s, v] : a)\n        g[s].push_back(v);\n    std::vector<U> z(a.size());\n\
    \    for (auto &row : g) {\n        auto &v = row.second;\n        std::sort(v.begin(),\
    \ v.end(), std::greater<>());\n        std::partial_sum(v.begin(), v.end(), v.begin());\n\
    \        for (std::size_t k = 1; k <= v.size(); ++k)\n            z[k - 1] +=\
    \ v[v.size() / k * k - 1];\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SchoolTeamSizeScoreProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SchoolTeamSizeScoreProfile.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\n\
    school_team_size_score_profile(std::span<const std::pair<int, std::uint32_t>>\
    \ a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"students\");\n    std::map<int, std::vector<U>> g;\n   \
    \ for (auto [s, v] : a)\n        g[s].push_back(v);\n    std::vector<U> z(a.size());\n\
    \    for (auto &row : g) {\n        auto &v = row.second;\n        std::sort(v.begin(),\
    \ v.end(), std::greater<>());\n        std::partial_sum(v.begin(), v.end(), v.begin());\n\
    \        for (std::size_t k = 1; k <= v.size(); ++k)\n            z[k - 1] +=\
    \ v[v.size() / k * k - 1];\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SchoolTeamSizeScoreProfile.hpp
  requiredBy:
  - tests/multiset_expansion_38_samples.cpp
  - tests/multiset_expansion_38.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SchoolTeamSizeScoreProfile.hpp
layout: document
title: "\u5B66\u6821\u5225\u306E\u6210\u7E3E\u304B\u3089\u3001\u6307\u5B9A\u30C1\u30FC\
  \u30E0\u4EBA\u6570\u3054\u3068\u306E\u6709\u52B9\u5F97\u70B9\u3092\u4E00\u62EC\u3067\
  \u6C42\u3081\u308B"
---

同じ学校の学生を強い順に $k$ 人ずつチームにする。学校ごとの最後の不足チームは参加できない。 全 $k=1,\ldots,N$ に対する参加学生の得点総和を返す。

## API

`school_team_size_score_profile(students)`。各人は(学校ID,非負32ビット得点)。返り値の添字 $k-1$ が人数 $k$。100万件以下。

~~~cpp
#include "daily/algorithm/SchoolTeamSizeScoreProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,std::uint32_t>>a{ {3,4},{4,9},{3,2} };auto z=school_team_size_score_profile(a);assert(z[0]==15&&z[1]==6&&z[2]==0);
}
~~~

## 正当性と計算量

各学校を降順にし、完全チームの人数 $m-(m\bmod k)$ までの累積和を加える。一校で検討する人数は $1$ からその学校の学生数までで、全校を合わせると $N$ 通りだけである。

時間 $O(N\log N)$、空間 $O(N)$。
