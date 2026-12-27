---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTaskBonusBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteTaskBonusBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/CompleteTaskBonusBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTaskBonusBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t complete_task_bonus_budget(unsigned n, std::span<const\
    \ std::uint32_t> times,\n                                                std::uint64_t\
    \ budget, std::uint32_t bonus = 1) {\n    using U = std::uint64_t;\n    if (n\
    \ > 10000 || times.empty() || times.size() > 1000)\n        throw std::out_of_range(\"\
    task dimensions\");\n    std::vector<unsigned> t(times.begin(), times.end());\n\
    \    std::sort(t.begin(), t.end());\n    if (!t.front())\n        throw std::invalid_argument(\"\
    positive duration\");\n    U sum = std::accumulate(t.begin(), t.end(), U{}), best\
    \ = 0;\n    for (unsigned f = 0; f <= n && U(f) * sum <= budget; ++f) {\n    \
    \    U left = budget - U(f) * sum, score = U(f) * (t.size() + U(bonus));\n   \
    \     for (std::size_t i = 0; i + 1 < t.size(); ++i) {\n            auto count\
    \ = std::min<U>(n - f, left / t[i]);\n            score += count;\n          \
    \  left -= count * t[i];\n        }\n        best = std::max(best, score);\n \
    \   }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteTaskBonusBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTaskBonusBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t complete_task_bonus_budget(unsigned n, std::span<const\
    \ std::uint32_t> times,\n                                                std::uint64_t\
    \ budget, std::uint32_t bonus = 1) {\n    using U = std::uint64_t;\n    if (n\
    \ > 10000 || times.empty() || times.size() > 1000)\n        throw std::out_of_range(\"\
    task dimensions\");\n    std::vector<unsigned> t(times.begin(), times.end());\n\
    \    std::sort(t.begin(), t.end());\n    if (!t.front())\n        throw std::invalid_argument(\"\
    positive duration\");\n    U sum = std::accumulate(t.begin(), t.end(), U{}), best\
    \ = 0;\n    for (unsigned f = 0; f <= n && U(f) * sum <= budget; ++f) {\n    \
    \    U left = budget - U(f) * sum, score = U(f) * (t.size() + U(bonus));\n   \
    \     for (std::size_t i = 0; i + 1 < t.size(); ++i) {\n            auto count\
    \ = std::min<U>(n - f, left / t[i]);\n            score += count;\n          \
    \  left -= count * t[i];\n        }\n        best = std::max(best, score);\n \
    \   }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompleteTaskBonusBudget.hpp
  requiredBy:
  - tests/multiset_expansion_25.cpp
  - tests/multiset_expansion_25_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompleteTaskBonusBudget.hpp
layout: document
title: "\u540C\u578B\u306E\u8AB2\u984C\u3054\u3068\u306B\u5168\u5C0F\u554F\u306E\u5B8C\
  \u4E86\u30DC\u30FC\u30CA\u30B9\u304C\u3042\u308B\u6642\u9593\u5185\u5F97\u70B9\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

同じ構成の課題が $N$ 個ある。各小問は一度だけ解けて1点、同じ課題を全て解くと追加で所定点を得る。全課題の同じ番号の小問は同じ時間を要する。 時間上限内の最大得点を返す。

## API

`complete_task_bonus_budget(tasks,times,budget,bonus=1)`。1課題1〜1000小問、各所要時間は正、課題数は1万以下。

~~~cpp
#include "daily/algorithm/CompleteTaskBonusBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>t{1,5}; assert(complete_task_bonus_budget(2,t,7)==4);
}
~~~

## 正当性と計算量

完答する課題数を決めその分を先に支払う。他の課題は少なくとも一問残すので、最大時間の小問を候補から外してよい。残った小問は各1点で、各型は未完の課題数まで選べるから、所要時間が短い順が最適。すべての完答数を比較する。

小問種類数 $K$、可能な完答数の最大値 $F$ として時間 $O(K\log K+(F+1)K)$、空間 $O(K)$。
