---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightQuotaTalentRatio.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightQuotaTalentRatio.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightQuotaTalentRatio.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightQuotaTalentRatio.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> weight_quota_talent_ratio(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> items,std::uint32_t w,std::uint32_t\
    \ scale=1000,std::size_t state_limit=2000000){\n    using U=std::uint64_t;using\
    \ W=std::int64_t;if(!w||!scale)throw std::invalid_argument(\"positive capacity\
    \ and scale\");if(U(w)+1>state_limit)throw std::length_error(\"weight quota table\"\
    );\n    U sw=0,sv=0,hi=0;constexpr U lim=std::numeric_limits<W>::max();for(auto\
    \ [weight,v]:items){if(!weight)throw std::invalid_argument(\"positive weight\"\
    );U points=U(scale)*v;\n        if(weight>lim-sw||points>lim-sv)throw std::overflow_error(\"\
    ratio arithmetic\");\n        sw+=weight;sv+=points;hi=std::max(hi,points/weight);}\n\
    \    if(sw<w)return std::nullopt;\n    if(hi>lim/sw)throw std::overflow_error(\"\
    ratio comparison sum\");\n    auto can=[&](U r){constexpr auto low=std::numeric_limits<W>::min();std::vector<W>\
    \ dp(std::size_t(w)+1,low);dp[0]=0;\n        for(auto [weight,v]:items){W value=W(U(v)*scale)-W(r*weight);for(std::size_t\
    \ j=dp.size();j--;)if(dp[j]!=low){auto to=std::min<U>(w,U(j)+weight);dp[to]=std::max(dp[to],dp[j]+value);}}return\
    \ dp[w]>=0;};\n    U lo=0;while(lo<hi){U diff=hi-lo,mid=lo+diff/2+diff%2;if(can(mid))lo=mid;else\
    \ hi=mid-1;}return lo;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightQuotaTalentRatio.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightQuotaTalentRatio.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> weight_quota_talent_ratio(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> items,std::uint32_t w,std::uint32_t\
    \ scale=1000,std::size_t state_limit=2000000){\n    using U=std::uint64_t;using\
    \ W=std::int64_t;if(!w||!scale)throw std::invalid_argument(\"positive capacity\
    \ and scale\");if(U(w)+1>state_limit)throw std::length_error(\"weight quota table\"\
    );\n    U sw=0,sv=0,hi=0;constexpr U lim=std::numeric_limits<W>::max();for(auto\
    \ [weight,v]:items){if(!weight)throw std::invalid_argument(\"positive weight\"\
    );U points=U(scale)*v;\n        if(weight>lim-sw||points>lim-sv)throw std::overflow_error(\"\
    ratio arithmetic\");\n        sw+=weight;sv+=points;hi=std::max(hi,points/weight);}\n\
    \    if(sw<w)return std::nullopt;\n    if(hi>lim/sw)throw std::overflow_error(\"\
    ratio comparison sum\");\n    auto can=[&](U r){constexpr auto low=std::numeric_limits<W>::min();std::vector<W>\
    \ dp(std::size_t(w)+1,low);dp[0]=0;\n        for(auto [weight,v]:items){W value=W(U(v)*scale)-W(r*weight);for(std::size_t\
    \ j=dp.size();j--;)if(dp[j]!=low){auto to=std::min<U>(w,U(j)+weight);dp[to]=std::max(dp[to],dp[j]+value);}}return\
    \ dp[w]>=0;};\n    U lo=0;while(lo<hi){U diff=hi-lo,mid=lo+diff/2+diff%2;if(can(mid))lo=mid;else\
    \ hi=mid-1;}return lo;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightQuotaTalentRatio.hpp
  requiredBy:
  - tests/multiset_expansion_12.cpp
  - tests/multiset_expansion_12_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightQuotaTalentRatio.hpp
layout: document
title: "\u6700\u4F4E\u7DCF\u91CD\u91CF\u3092\u6E80\u305F\u3057\u306A\u304C\u3089\u5358\
  \u4F4D\u91CD\u91CF\u3042\u305F\u308A\u306E\u80FD\u529B\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

各品は正の重さと非負の能力を持ち、高々一度使える。選んだ品の総重量は $W$ 以上でなければならない。 能力総和を重量総和で割った値の最大値について、指定倍率を掛けた床を整数で求める。

## API

`weight_quota_talent_ratio(items,w,scale=1000,state_limit=2000000)`。$W$, scale は正。最低重量に届かないとき `nullopt`。重さ・能力は32ビット。比較用の和が符号付き64ビットで安全に表現できる範囲を要求する。

~~~cpp
#include "daily/algorithm/WeightQuotaTalentRatio.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {3,5},{1,4} }; assert(weight_quota_talent_ratio(a,4)==2250);
}
~~~

## 正当性と計算量

整数比率 $r$ が達成可能である条件は重さ条件を満たす組で $\sum(\text{scale}\,t_i-rw_i)\ge0$ となること。総重量の状態は最低重量に達したら同じ状態にまとめ、その一次式の最大値を0/1 DPで求める。二分探索の上端は単独品の比率の最大でよく、比較は全て整数で行う。

単独比率の上界 $V$、品数 $N$ として時間 $O(NW\log(V+2))$、空間 $O(W)$。
