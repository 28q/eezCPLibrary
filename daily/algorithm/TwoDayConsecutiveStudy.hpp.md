---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDayConsecutiveStudy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDayConsecutiveStudy.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoDayConsecutiveStudy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDayConsecutiveStudy.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoDayStudyPlan {\n    std::vector<std::uint32_t>\
    \ first, second;\n};\ninline TwoDayStudyPlan two_day_consecutive_study(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (a > 1000000000 || b > 1000000000)\n        throw\
    \ std::out_of_range(\"daily budget <=1e9\");\n    using U = std::uint64_t;\n \
    \   std::uint32_t k = 0;\n    U total = 0;\n    while (total + k + 1 <= U(a) +\
    \ b)\n        total += ++k;\n    U left = std::min<U>(total, a);\n    TwoDayStudyPlan\
    \ z;\n    for (auto i = k; i; --i) {\n        if (i <= left) {\n            left\
    \ -= i;\n            z.first.push_back(i);\n        } else\n            z.second.push_back(i);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDayConsecutiveStudy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDayConsecutiveStudy.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoDayStudyPlan {\n    std::vector<std::uint32_t>\
    \ first, second;\n};\ninline TwoDayStudyPlan two_day_consecutive_study(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (a > 1000000000 || b > 1000000000)\n        throw\
    \ std::out_of_range(\"daily budget <=1e9\");\n    using U = std::uint64_t;\n \
    \   std::uint32_t k = 0;\n    U total = 0;\n    while (total + k + 1 <= U(a) +\
    \ b)\n        total += ++k;\n    U left = std::min<U>(total, a);\n    TwoDayStudyPlan\
    \ z;\n    for (auto i = k; i; --i) {\n        if (i <= left) {\n            left\
    \ -= i;\n            z.first.push_back(i);\n        } else\n            z.second.push_back(i);\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoDayConsecutiveStudy.hpp
  requiredBy:
  - tests/multiset_expansion_22_samples.cpp
  - tests/multiset_expansion_22.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoDayConsecutiveStudy.hpp
layout: document
title: "\u6B63\u6574\u6570 1,2,\u2026 \u306E\u4E8C\u5BB9\u91CF\u3078\u306E\u91CD\u8907\
  \u306A\u3057\u6700\u5927\u500B\u6570\u5272\u5F53"
---

教材 $i$ は正整数 $i$ 時間を要し、一冊を二日に分けることはできない。二日それぞれの時間上限が与えられる。 読める最大冊数を達成する、重複しない二日分の教材番号を返す。

## API

`two_day_consecutive_study(day1,day2)`。各時間上限は $10^9$ まで。

~~~cpp
#include "daily/algorithm/TwoDayConsecutiveStudy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=two_day_consecutive_study(4,2); assert(z.first.size()+z.second.size()==3);
}
~~~

## 正当性と計算量

次に $k$ 冊を読み切るための最小時間は $k(k+1)/2$。この合計が予算合計以下の最大 $k$ を取り、$1,\ldots,k$ を割り当てる。これらの整数の部分和では0から総和までのすべての時間が作れ、大きい番号から一日目の目標残量に入るものを選べばよい。

回答冊数 $K$ に対して時間 $O(K+1)$、出力以外の空間 $O(1)$。
