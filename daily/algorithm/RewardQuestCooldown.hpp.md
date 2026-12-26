---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RewardQuestCooldown.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardQuestCooldown.hpp
  bundledCode: "#line 2 \"daily/algorithm/RewardQuestCooldown.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RewardQuestCooldown.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct QuestCooldown{enum class Kind{impossible,finite,unlimited};Kind\
    \ kind;std::uint32_t days;};\ninline QuestCooldown longest_reward_cooldown(std::span<const\
    \ std::uint32_t> rewards,std::uint32_t days,std::uint64_t target){\n    using\
    \ Kind=QuestCooldown::Kind;using U=std::uint64_t;if(!target)return {Kind::unlimited,0};\n\
    \    if(!days||rewards.empty())return {Kind::impossible,0};\n    std::vector<std::uint32_t>\
    \ a(rewards.begin(),rewards.end());std::sort(a.rbegin(),a.rend());a.resize(std::min<std::size_t>(a.size(),days));\n\
    \    std::vector<U> sum(a.size()+1);for(std::size_t i=0;i<a.size();++i)sum[i+1]=sum[i]+a[i];\n\
    \    if(sum.back()>=target)return {Kind::unlimited,0};\n    if(U(a.front())*days<target)return\
    \ {Kind::impossible,0};\n    auto enough=[&](U k){U cycle=k+1;return (days/cycle)*sum[std::min<U>(a.size(),cycle)]+sum[std::min<U>(a.size(),days%cycle)]>=target;};\n\
    \    U lo=0,hi=days-1;while(lo<hi){auto mid=(lo+hi+1)/2;if(enough(mid))lo=mid;else\
    \ hi=mid-1;}\n    return {Kind::finite,std::uint32_t(lo)};\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RewardQuestCooldown.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RewardQuestCooldown.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct QuestCooldown{enum class Kind{impossible,finite,unlimited};Kind\
    \ kind;std::uint32_t days;};\ninline QuestCooldown longest_reward_cooldown(std::span<const\
    \ std::uint32_t> rewards,std::uint32_t days,std::uint64_t target){\n    using\
    \ Kind=QuestCooldown::Kind;using U=std::uint64_t;if(!target)return {Kind::unlimited,0};\n\
    \    if(!days||rewards.empty())return {Kind::impossible,0};\n    std::vector<std::uint32_t>\
    \ a(rewards.begin(),rewards.end());std::sort(a.rbegin(),a.rend());a.resize(std::min<std::size_t>(a.size(),days));\n\
    \    std::vector<U> sum(a.size()+1);for(std::size_t i=0;i<a.size();++i)sum[i+1]=sum[i]+a[i];\n\
    \    if(sum.back()>=target)return {Kind::unlimited,0};\n    if(U(a.front())*days<target)return\
    \ {Kind::impossible,0};\n    auto enough=[&](U k){U cycle=k+1;return (days/cycle)*sum[std::min<U>(a.size(),cycle)]+sum[std::min<U>(a.size(),days%cycle)]>=target;};\n\
    \    U lo=0,hi=days-1;while(lo<hi){auto mid=(lo+hi+1)/2;if(enough(mid))lo=mid;else\
    \ hi=mid-1;}\n    return {Kind::finite,std::uint32_t(lo)};\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RewardQuestCooldown.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RewardQuestCooldown.hpp
layout: document
title: "\u76EE\u6A19\u5831\u916C\u3092\u9054\u6210\u3067\u304D\u308B\u6700\u9577\u306E\
  \u518D\u4F7F\u7528\u5F85\u3061\u65E5\u6570\u3092\u6C42\u3081\u308B"
---

各仕事には一定の非負報酬があり、1 日に 1 件まで実行できる。同じ仕事は実行の間に少なくとも $k$ 日の別日を挟まなければならない。 期限 $D$ 日で目標に届く最大の $k$、不可能、または制限なしを判定する。

## API

`longest_reward_cooldown(rewards,days,target)` は `QuestCooldown::Kind::{impossible,finite,unlimited}` と有限時の `days`。1 日休んでもよい。日数と各報酬は32ビット、目標は64ビット。

~~~cpp
#include "daily/algorithm/RewardQuestCooldown.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{4,3}; auto k=longest_reward_cooldown(a,4,12); assert(k.kind==QuestCooldown::Kind::finite && k.days==1);
}
~~~

## 正当性と計算量

長さ $k+1$ の各ブロックでは同じ仕事を二度使えない。従ってフルブロックは上位 $\min(N,k+1)$ 個の和、余りもその長さまでの上位和が上限。各ブロックに同じ上位順を繰り返せば境界でも間隔を守り、同時達成できる。$k$ が大きいほど可能収入は増えない。再使用なしでも足りれば上限なし、毎日最善でも届かなければ不可能。

時間 $O(N\log N+\log(D+2))$、空間 $O(N)$。
