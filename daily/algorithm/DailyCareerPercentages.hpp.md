---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailyCareerPercentages.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyCareerPercentages.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailyCareerPercentages.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyCareerPercentages.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\nstruct DailyCareerRecord{unsigned\
    \ today_wins,today_losses,past_wins,past_losses;};\ninline std::optional<DailyCareerRecord>\
    \ daily_career_percentages(std::uint64_t limit,unsigned day,unsigned all){\n \
    \   if(day>100||all>100)throw std::invalid_argument(\"percentage 0..100\");\n\
    \    unsigned gd=std::gcd(day,100u),ga=std::gcd(all,100u),n=100/gd,w=day/gd,l=n-w,p=all/ga,q=(100-all)/ga;\n\
    \    if(n>limit||(!p&&w)||(!q&&l))return std::nullopt;\n    unsigned k=std::max(p?(w+p-1)/p:0u,q?(l+q-1)/q:0u);return\
    \ DailyCareerRecord{w,l,k*p-w,k*q-l};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyCareerPercentages.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailyCareerPercentages.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\nstruct DailyCareerRecord{unsigned\
    \ today_wins,today_losses,past_wins,past_losses;};\ninline std::optional<DailyCareerRecord>\
    \ daily_career_percentages(std::uint64_t limit,unsigned day,unsigned all){\n \
    \   if(day>100||all>100)throw std::invalid_argument(\"percentage 0..100\");\n\
    \    unsigned gd=std::gcd(day,100u),ga=std::gcd(all,100u),n=100/gd,w=day/gd,l=n-w,p=all/ga,q=(100-all)/ga;\n\
    \    if(n>limit||(!p&&w)||(!q&&l))return std::nullopt;\n    unsigned k=std::max(p?(w+p-1)/p:0u,q?(l+q-1)/q:0u);return\
    \ DailyCareerRecord{w,l,k*p-w,k*q-l};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DailyCareerPercentages.hpp
  requiredBy:
  - tests/multiset_expansion_17_samples.cpp
  - tests/multiset_expansion_17.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailyCareerPercentages.hpp
layout: document
title: "\u4ECA\u65E5\u306E\u8A66\u5408\u6570\u306E\u4E0A\u9650\u3092\u5B88\u3063\u3066\
  \u4ECA\u65E5\u3068\u901A\u7B97\u306E\u4E8C\u3064\u306E\u52DD\u7387\u3092\u540C\u6642\
  \u306B\u5B9F\u73FE\u3059\u308B"
---

今日少なくとも一試合、多くても $N$ 試合行う。今日の勝率と過去を含む通算勝率がそれぞれ指定した整数パーセントにぴったり一致する必要がある。 実現できる勝敗数の一例を今日と過去に分けて返す。

## API

`daily_career_percentages(limit,today_pct,overall_pct)`。両率は0..100。勝敗数は今日・通算とも整数で、解がなければ `nullopt`。

~~~cpp
#include "daily/algorithm/DailyCareerPercentages.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=daily_career_percentages(4,75,50); assert(z && z->today_wins==3 && z->past_losses==2);
}
~~~

## 正当性と計算量

今日の最少試合数は既約分母 $100/\gcd(P,100)$。これが上限以下ならこの件数を使ってよい。通算の勝敗の基礎ブロックを既約比から作り、今日の勝数と敗数の両方を含めるまで整数倍する。通算でゼロの側が今日正数なら不可能。

定数時間・定数空間（率は0..100）。
