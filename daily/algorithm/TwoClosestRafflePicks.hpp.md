---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoClosestRafflePicks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoClosestRafflePicks.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoClosestRafflePicks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoClosestRafflePicks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RaffleTwoPickPlan\
    \ {\n    std::uint32_t covered, first, second;\n};\ninline RaffleTwoPickPlan two_closest_raffle_picks(std::uint32_t\
    \ k, std::vector<std::uint32_t> s) {\n    if (!k || k > 1000000000)\n        throw\
    \ std::invalid_argument(\"raffle domain\");\n    for (auto x : s)\n        if\
    \ (!x || x > k)\n            throw std::out_of_range(\"sold pick\");\n    if (s.empty())\n\
    \        return {k, 1, 1};\n    std::sort(s.begin(), s.end());\n    s.erase(std::unique(s.begin(),\
    \ s.end()), s.end());\n    RaffleTwoPickPlan best{0, 1, 1};\n    using P = std::pair<std::uint32_t,\
    \ std::uint32_t>;\n    P a{0, 1}, b{0, 1};\n    auto gap = [&](std::uint32_t g,\
    \ std::uint32_t p, std::uint32_t q, bool inner) {\n        if (!g)\n         \
    \   return;\n        P z{inner ? (g + 1) / 2 : g, p};\n        if (z > a) {\n\
    \            b = a;\n            a = z;\n        } else if (z > b)\n         \
    \   b = z;\n        if (g > best.covered)\n            best = {g, p, q};\n   \
    \ };\n    gap(s[0] - 1, s[0] > 1 ? s[0] - 1 : 1, 1, false);\n    for (std::size_t\
    \ i = 1; i < s.size(); ++i)\n        gap(s[i] - s[i - 1] - 1, s[i - 1] + 1, s[i]\
    \ - 1, true);\n    gap(k - s.back(), s.back() < k ? s.back() + 1 : k, k, false);\n\
    \    if (a.first + b.first > best.covered)\n        best = {a.first + b.first,\
    \ a.second, b.second};\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoClosestRafflePicks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoClosestRafflePicks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RaffleTwoPickPlan\
    \ {\n    std::uint32_t covered, first, second;\n};\ninline RaffleTwoPickPlan two_closest_raffle_picks(std::uint32_t\
    \ k, std::vector<std::uint32_t> s) {\n    if (!k || k > 1000000000)\n        throw\
    \ std::invalid_argument(\"raffle domain\");\n    for (auto x : s)\n        if\
    \ (!x || x > k)\n            throw std::out_of_range(\"sold pick\");\n    if (s.empty())\n\
    \        return {k, 1, 1};\n    std::sort(s.begin(), s.end());\n    s.erase(std::unique(s.begin(),\
    \ s.end()), s.end());\n    RaffleTwoPickPlan best{0, 1, 1};\n    using P = std::pair<std::uint32_t,\
    \ std::uint32_t>;\n    P a{0, 1}, b{0, 1};\n    auto gap = [&](std::uint32_t g,\
    \ std::uint32_t p, std::uint32_t q, bool inner) {\n        if (!g)\n         \
    \   return;\n        P z{inner ? (g + 1) / 2 : g, p};\n        if (z > a) {\n\
    \            b = a;\n            a = z;\n        } else if (z > b)\n         \
    \   b = z;\n        if (g > best.covered)\n            best = {g, p, q};\n   \
    \ };\n    gap(s[0] - 1, s[0] > 1 ? s[0] - 1 : 1, 1, false);\n    for (std::size_t\
    \ i = 1; i < s.size(); ++i)\n        gap(s[i] - s[i - 1] - 1, s[i - 1] + 1, s[i]\
    \ - 1, true);\n    gap(k - s.back(), s.back() < k ? s.back() + 1 : k, k, false);\n\
    \    if (a.first + b.first > best.covered)\n        best = {a.first + b.first,\
    \ a.second, b.second};\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoClosestRafflePicks.hpp
  requiredBy:
  - tests/multiset_expansion_18.cpp
  - tests/multiset_expansion_18_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoClosestRafflePicks.hpp
layout: document
title: "\u6574\u6570\u304F\u3058\u306E\u756A\u53F7\u3092\u4E8C\u3064\u9078\u3073\u3001\
  \u65E2\u8CA9\u756A\u53F7\u306B\u53B3\u5BC6\u8DDD\u96E2\u3067\u52DD\u3064\u62BD\u9078\
  \u7D50\u679C\u3092\u6700\u5927\u5316\u3059\u308B"
---

区間 $[1,K]$ の既販番号が与えられる。番号を二つ追加し、抽選値と追加番号の最小距離が既販番号との最小距離より小さいと当選する。同じ番号も選べる。 当選する抽選値の最大個数と、それを実現する二番号を返す。

## API

`two_closest_raffle_picks(k,sold)`。$1\le K\le 10^9$。既販が空なら全結果に勝つ。同点は勝ちに数えない。

~~~cpp
#include "daily/algorithm/TwoClosestRafflePicks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=two_closest_raffle_picks(10,{1,10}); assert(z.covered==8 && z.first==2 && z.second==9);
}
~~~

## 正当性と計算量

既販間の空白長を $g$ とする。一番号だけなら隣の既販番号の直近に置いて $\lceil g/2\rceil$ 個を覆え、二番号なら両端に置き全 $g$ 個を覆える。外端の空白は一番号で全体を覆える。二つの異なる空白の一番号利得上位2件と、一つの空白に二番号を置く利得を比較する。

既販数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
