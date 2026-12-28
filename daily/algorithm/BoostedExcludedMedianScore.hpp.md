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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedExcludedMedianScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostedExcludedMedianScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoostedExcludedMedianScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedExcludedMedianScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t boosted_excluded_median_score(std::span<const std::uint32_t>\
    \ a,\n                                                   std::span<const unsigned>\
    \ f, std::uint64_t k) {\n    using U = std::uint64_t;\n    auto n = a.size();\n\
    \    if (n < 2 || n > 1000000 || f.size() != n || k > 1000000000000000000ULL)\n\
    \        throw std::invalid_argument(\"domain\");\n    for (auto x : f)\n    \
    \    if (x > 1)\n            throw std::invalid_argument(\"flag\");\n    std::vector<std::size_t>\
    \ p(n);\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return a[i] < a[j]; });\n    std::size_t t =\
    \ (n - 2) / 2, fixed = n;\n    U best = 0;\n    for (std::size_t j = 0; j < n;\
    \ ++j) {\n        auto i = p[j];\n        if (f[i])\n            best = std::max(best,\
    \ U(a[i]) + k + a[p[t + (j <= t)]]);\n        else\n            fixed = i;\n \
    \   }\n    if (fixed == n)\n        return best;\n    auto enough = [&](U x) {\n\
    \        std::size_t have = 0;\n        U rem = k;\n        for (auto it = p.rbegin();\
    \ it != p.rend(); ++it) {\n            auto j = *it;\n            if (j == fixed)\n\
    \                continue;\n            if (a[j] >= x)\n                ++have;\n\
    \            else if (f[j] && x - a[j] <= rem) {\n                rem -= x - a[j];\n\
    \                ++have;\n            }\n        }\n        return have >= n -\
    \ 1 - t;\n    };\n    U l = 0, r = U(a[p.back()]) + k + 1;\n    while (r - l >\
    \ 1) {\n        auto m = (l + r) / 2;\n        if (enough(m))\n            l =\
    \ m;\n        else\n            r = m;\n    }\n    return std::max(best, U(a[fixed])\
    \ + l);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostedExcludedMedianScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedExcludedMedianScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t boosted_excluded_median_score(std::span<const std::uint32_t>\
    \ a,\n                                                   std::span<const unsigned>\
    \ f, std::uint64_t k) {\n    using U = std::uint64_t;\n    auto n = a.size();\n\
    \    if (n < 2 || n > 1000000 || f.size() != n || k > 1000000000000000000ULL)\n\
    \        throw std::invalid_argument(\"domain\");\n    for (auto x : f)\n    \
    \    if (x > 1)\n            throw std::invalid_argument(\"flag\");\n    std::vector<std::size_t>\
    \ p(n);\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return a[i] < a[j]; });\n    std::size_t t =\
    \ (n - 2) / 2, fixed = n;\n    U best = 0;\n    for (std::size_t j = 0; j < n;\
    \ ++j) {\n        auto i = p[j];\n        if (f[i])\n            best = std::max(best,\
    \ U(a[i]) + k + a[p[t + (j <= t)]]);\n        else\n            fixed = i;\n \
    \   }\n    if (fixed == n)\n        return best;\n    auto enough = [&](U x) {\n\
    \        std::size_t have = 0;\n        U rem = k;\n        for (auto it = p.rbegin();\
    \ it != p.rend(); ++it) {\n            auto j = *it;\n            if (j == fixed)\n\
    \                continue;\n            if (a[j] >= x)\n                ++have;\n\
    \            else if (f[j] && x - a[j] <= rem) {\n                rem -= x - a[j];\n\
    \                ++have;\n            }\n        }\n        return have >= n -\
    \ 1 - t;\n    };\n    U l = 0, r = U(a[p.back()]) + k + 1;\n    while (r - l >\
    \ 1) {\n        auto m = (l + r) / 2;\n        if (enough(m))\n            l =\
    \ m;\n        else\n            r = m;\n    }\n    return std::max(best, U(a[fixed])\
    \ + l);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoostedExcludedMedianScore.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoostedExcludedMedianScore.hpp
layout: document
title: "\u52A0\u7B97\u3067\u304D\u308B\u4F4D\u7F6E\u3092\u5236\u9650\u3057\u3066\u3001\
  \u4E00\u8981\u7D20\u3068\u305D\u308C\u3092\u9664\u304F\u4E0B\u5074\u4E2D\u592E\u5024\
  \u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

非負整数列の印のある位置だけに合計 $K$ 回まで1を加え、一要素を選ぶ。 選択値と残りの下側中央値の和を最大化した値を返す。

## API

`boosted_excluded_median_score(a,flags,k)`。長さ2〜100万、予算 $10^{18}$ 以下。

~~~cpp
#include "daily/algorithm/BoostedExcludedMedianScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,5,3};std::vector<unsigned>f{1,0,1};assert(boosted_excluded_median_score(a,f,2)==8);
}
~~~

## 正当性と計算量

選択値を加算可能なら、中央値に1を足すのに一手以上かかるから全加算を選択値に使える。加算不能の候補では最大値を選べばよい。より大きな候補に差し替えた際の中央値の低下は候補差以下。残りの必要人数を閾値まで上げるには加算可能な大きい値から先に使い、達成可能な閾値を二分探索する。

時間 $O(N\log N+N\log(V+K+2))$、空間 $O(N)$。$V$ は最大初期値。
