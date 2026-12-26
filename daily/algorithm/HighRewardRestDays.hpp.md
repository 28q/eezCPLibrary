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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HighRewardRestDays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HighRewardRestDays.hpp
  bundledCode: "#line 2 \"daily/algorithm/HighRewardRestDays.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HighRewardRestDays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t max_rest_day_rewards(std::span<const std::uint32_t>\
    \ rewards,std::uint32_t days,std::uint32_t limit,std::uint32_t rest){\n    using\
    \ U=std::uint64_t;if(rewards.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many rewards\");\n    std::vector<std::uint32_t> high,low;for(auto\
    \ v:rewards)(v>limit?high:low).push_back(v);std::sort(high.rbegin(),high.rend());std::sort(low.rbegin(),low.rend());\n\
    \    std::vector<U> prefix(low.size()+1);for(std::size_t i=0;i<low.size();++i)prefix[i+1]=prefix[i]+low[i];\n\
    \    U sum=0,best=prefix[std::min<std::size_t>(low.size(),days)];\n    for(U h=1;h<=high.size();++h){U\
    \ needed=h+(h-1)*rest;if(needed>days)break;sum+=high[h-1];best=std::max(best,sum+prefix[std::min<U>(low.size(),days-needed)]);}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HighRewardRestDays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HighRewardRestDays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t max_rest_day_rewards(std::span<const std::uint32_t>\
    \ rewards,std::uint32_t days,std::uint32_t limit,std::uint32_t rest){\n    using\
    \ U=std::uint64_t;if(rewards.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many rewards\");\n    std::vector<std::uint32_t> high,low;for(auto\
    \ v:rewards)(v>limit?high:low).push_back(v);std::sort(high.rbegin(),high.rend());std::sort(low.rbegin(),low.rend());\n\
    \    std::vector<U> prefix(low.size()+1);for(std::size_t i=0;i<low.size();++i)prefix[i+1]=prefix[i]+low[i];\n\
    \    U sum=0,best=prefix[std::min<std::size_t>(low.size(),days)];\n    for(U h=1;h<=high.size();++h){U\
    \ needed=h+(h-1)*rest;if(needed>days)break;sum+=high[h-1];best=std::max(best,sum+prefix[std::min<U>(low.size(),days-needed)]);}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HighRewardRestDays.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HighRewardRestDays.hpp
layout: document
title: "\u5927\u304D\u3044\u5831\u916C\u306E\u5F8C\u306B\u9023\u4F11\u3092\u5165\u308C\
  \u3001\u671F\u9650\u5185\u306E\u53CE\u5165\u3092\u6700\u5927\u5316\u3059\u308B"
---

各仕事は一度だけ選べ、任意の日に一件実行できる。報酬が $M$ を超す仕事の翌日から $d$ 日間は全ての仕事ができない。 与えられた日数内で得られる最大の報酬を求める。

## API

`max_rest_day_rewards(rewards,days,limit,rest)`。全報酬・日数は非負32ビット。使わない仕事や空き日を許す。全仕事数は32ビット以内。

~~~cpp
#include "daily/algorithm/HighRewardRestDays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{9,8,5,5}; assert(max_rest_day_rewards(a,4,5,2)==19);
}
~~~

## 正当性と計算量

大報酬を $h$ 件選ぶなら、それらと間の休みは少なくとも $h+(h-1)d$ 日（$h>0$）。残り日数には小報酬を入れられる。小報酬を先に並べ、後ろに大報酬と必要な休みを交互に置けばこの上界は達成できる。件数ごとの最大収入は各グループの降順累積和で得られる。

仕事数 $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。
