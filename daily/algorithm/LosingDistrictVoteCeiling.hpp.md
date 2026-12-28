---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LosingDistrictVoteCeiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LosingDistrictVoteCeiling.hpp
  bundledCode: "#line 2 \"daily/algorithm/LosingDistrictVoteCeiling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LosingDistrictVoteCeiling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t, std::vector<std::uint32_t>>\n\
    losing_district_vote_ceiling(std::span<const std::uint32_t> pop, std::size_t win_limit)\
    \ {\n  std::vector<std::size_t> idx(pop.size());\n  std::iota(idx.begin(), idx.end(),\
    \ std::size_t{0});\n  std::sort(idx.begin(), idx.end(), [&](auto a, auto b) {\
    \ return pop[a] > pop[b]; });\n  std::vector<std::uint32_t> v(pop.size());\n \
    \ std::uint64_t total = 0;\n  for (std::size_t i = 0; i < idx.size(); ++i) {\n\
    \    auto j = idx[i];\n    if (!(pop[j] & 1)) {\n      throw std::invalid_argument(\"\
    positive odd population required\");\n    }\n    v[j] = i < win_limit ? pop[j]\
    \ : pop[j] / 2;\n    total += v[j];\n  }\n  return {total, std::move(v)};\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LosingDistrictVoteCeiling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LosingDistrictVoteCeiling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::uint64_t, std::vector<std::uint32_t>>\n\
    losing_district_vote_ceiling(std::span<const std::uint32_t> pop, std::size_t win_limit)\
    \ {\n  std::vector<std::size_t> idx(pop.size());\n  std::iota(idx.begin(), idx.end(),\
    \ std::size_t{0});\n  std::sort(idx.begin(), idx.end(), [&](auto a, auto b) {\
    \ return pop[a] > pop[b]; });\n  std::vector<std::uint32_t> v(pop.size());\n \
    \ std::uint64_t total = 0;\n  for (std::size_t i = 0; i < idx.size(); ++i) {\n\
    \    auto j = idx[i];\n    if (!(pop[j] & 1)) {\n      throw std::invalid_argument(\"\
    positive odd population required\");\n    }\n    v[j] = i < win_limit ? pop[j]\
    \ : pop[j] / 2;\n    total += v[j];\n  }\n  return {total, std::move(v)};\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LosingDistrictVoteCeiling.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LosingDistrictVoteCeiling.hpp
layout: document
title: "\u52DD\u5229\u5730\u533A\u6570\u306E\u4E0A\u9650\u3092\u5B88\u3063\u3066\u96C6\
  \u3081\u3089\u308C\u308B\u6700\u591A\u5F97\u7968\u3092\u6C42\u3081\u308B"
---

二候補が全票を分け、各地区で過半数を取った候補が勝つ。奇数の地区人口と獲得可能な地区数の上限を与える。 その上限を超えない最大総得票と、各地区における達成票数を返す。

## API

<code>losing_district_vote_ceiling(pop,win_limit)</code>。人口は正の奇数。上限を地区数以上にすれば全地区を獲得できる。

~~~cpp
#include "daily/algorithm/LosingDistrictVoteCeiling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{11,3,3};assert(losing_district_vote_ceiling(p,1).first==13);
}
~~~

## 正当性と計算量

負ける地区の得票上限は人口の半分の切り捨て。勝つ場合の増分は残りの全人口なので、増分の大きな地区から上限個を選ぶ。

時間 $O(N\log N)$、空間 $O(N)$。
