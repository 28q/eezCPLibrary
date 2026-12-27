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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrebidAlternatingDraft.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrebidAlternatingDraft.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrebidAlternatingDraft.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrebidAlternatingDraft.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PrebidDraftPlan {\n    std::uint64_t gap;\n    std::vector<std::uint32_t>\
    \ added;\n};\ninline PrebidDraftPlan prebid_alternating_draft(std::span<const\
    \ std::uint32_t> a, std::uint64_t budget) {\n    if (a.size() > 1000000)\n   \
    \     throw std::length_error(\"draft size\");\n    std::vector<std::size_t> p(a.size());\n\
    \    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(),\
    \ [&](auto x, auto y) { return a[x] > a[y]; });\n    PrebidDraftPlan z{p.size()\
    \ % 2 ? a[p.back()] : 0, std::vector<std::uint32_t>(p.size())};\n    for (std::size_t\
    \ i = 1; i < p.size(); i += 2) {\n        auto gap = a[p[i - 1]] - a[p[i]];\n\
    \        auto use = std::min<std::uint64_t>(budget, gap);\n        budget -= use;\n\
    \        z.added[p[i]] = static_cast<std::uint32_t>(use);\n        z.gap += gap\
    \ - use;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrebidAlternatingDraft.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrebidAlternatingDraft.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PrebidDraftPlan {\n    std::uint64_t gap;\n    std::vector<std::uint32_t>\
    \ added;\n};\ninline PrebidDraftPlan prebid_alternating_draft(std::span<const\
    \ std::uint32_t> a, std::uint64_t budget) {\n    if (a.size() > 1000000)\n   \
    \     throw std::length_error(\"draft size\");\n    std::vector<std::size_t> p(a.size());\n\
    \    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(),\
    \ [&](auto x, auto y) { return a[x] > a[y]; });\n    PrebidDraftPlan z{p.size()\
    \ % 2 ? a[p.back()] : 0, std::vector<std::uint32_t>(p.size())};\n    for (std::size_t\
    \ i = 1; i < p.size(); i += 2) {\n        auto gap = a[p[i - 1]] - a[p[i]];\n\
    \        auto use = std::min<std::uint64_t>(budget, gap);\n        budget -= use;\n\
    \        z.added[p[i]] = static_cast<std::uint32_t>(use);\n        z.gap += gap\
    \ - use;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrebidAlternatingDraft.hpp
  requiredBy:
  - tests/multiset_expansion_26_samples.cpp
  - tests/multiset_expansion_26.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrebidAlternatingDraft.hpp
layout: document
title: "\u4EA4\u4E92\u6307\u540D\u306E\u524D\u306B\u5F8C\u624B\u304C\u5024\u3092\u5897\
  \u3084\u305B\u308B\u3068\u304D\u3001\u5148\u624B\u306E\u53D6\u308A\u5206\u512A\u4F4D\
  \u3092\u6700\u5C0F\u5316\u3059\u308B"
---

共通評価の非負整数品を二人が一個ずつ交互に取り、先手は取り分の差を最大化、後手は最小化する。ゲーム前に後手は評価値を合計 $K$ まで増やせる。 最終差の最小値と達成する元添字別の増加量を返す。

## API

`prebid_alternating_draft(values,budget)`。各値は32ビット非負、100万件まで。値上げは任意で全予算を使い切る必要はない。

~~~cpp
#include "daily/algorithm/PrebidAlternatingDraft.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,4,1}; assert(prebid_alternating_draft(a,3).gap==2);
}
~~~

## 正当性と計算量

固定値なら高い品から順番に取ることが最適。降順の隣接二品の差を合計し、奇数個なら最後の値を足したものが差になる。一単位の値上げがこの差を変えられるのは高々1で、奇数なら最小値も下限。各組の後ろの値だけを前の値まで引き上げれば、使える予算の範囲でこの下界に一致する。

時間 $O(N\log N)$、空間 $O(N)$。
