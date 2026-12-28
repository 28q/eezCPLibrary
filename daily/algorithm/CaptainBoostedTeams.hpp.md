---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CaptainBoostedTeams.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CaptainBoostedTeams.hpp
  bundledCode: "#line 2 \"daily/algorithm/CaptainBoostedTeams.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CaptainBoostedTeams.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<std::size_t>>\
    \ captain_boosted_teams(std::span<const std::uint32_t> strength,\n           \
    \                                                        std::uint64_t threshold)\
    \ {\n    std::vector<std::size_t> p(strength.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return strength[i] > strength[j]; });\n    std::vector<std::vector<std::size_t>>\
    \ z;\n    std::size_t l = 0, r = p.size();\n    while (l < r) {\n        auto\
    \ a = strength[p[l]];\n        if (!a || threshold / a >= r - l)\n           \
    \ break;\n        auto extra = threshold / a;\n        auto &v = z.emplace_back();\n\
    \        v.push_back(p[l++]);\n        while (extra--)\n            v.push_back(p[--r]);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CaptainBoostedTeams.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CaptainBoostedTeams.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<std::size_t>>\
    \ captain_boosted_teams(std::span<const std::uint32_t> strength,\n           \
    \                                                        std::uint64_t threshold)\
    \ {\n    std::vector<std::size_t> p(strength.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return strength[i] > strength[j]; });\n    std::vector<std::vector<std::size_t>>\
    \ z;\n    std::size_t l = 0, r = p.size();\n    while (l < r) {\n        auto\
    \ a = strength[p[l]];\n        if (!a || threshold / a >= r - l)\n           \
    \ break;\n        auto extra = threshold / a;\n        auto &v = z.emplace_back();\n\
    \        v.push_back(p[l++]);\n        while (extra--)\n            v.push_back(p[--r]);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CaptainBoostedTeams.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CaptainBoostedTeams.hpp
layout: document
title: "\u73ED\u9577\u306E\u80FD\u529B\u3092\u5168\u54E1\u304C\u4F7F\u3048\u308B\u8A66\
  \u5408\u3067\u3001\u3057\u304D\u3044\u5024\u3092\u53B3\u5BC6\u306B\u8D85\u3048\u308B\
  \u73ED\u306E\u6700\u5927\u6570\u3092\u6C42\u3081\u308B"
---

各人の能力があり、一班の得点は人数と班内の最大能力の積になる。互いに素な任意の班を作り、余った人は参加しなくてよい。 得点がしきい値を超える最多の班とそのメンバーを返す。

## API

`captain_boosted_teams(strength,threshold)`。能力は非負32ビット、しきい値は非負64ビット。班の先頭添字が班長。

~~~cpp
#include "daily/algorithm/CaptainBoostedTeams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{7,6,1,1,1};auto z=captain_boosted_teams(a,10);assert(z.size()==2);
}
~~~

## 正当性と計算量

残る最強者を班長にするのが必要人数を最少にする。必要な他メンバーは最弱者から取ってよく、より強い人を残すと将来の班長候補が悪化しない。残り人数が最強者に必要な数にも足りなければ以後の全班も作れない。

時間 $O(N\log N)$、空間 $O(N)$。
