---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TriggeredRebateShopping.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriggeredRebateShopping.hpp
  bundledCode: "#line 2 \"daily/algorithm/TriggeredRebateShopping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TriggeredRebateShopping.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RebateShoppingChoice{std::uint64_t value=0,listed=0;};\n\
    inline RebateShoppingChoice triggered_rebate_shopping(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ items,std::uint32_t budget,std::uint32_t threshold,std::uint32_t rebate,std::size_t\
    \ cap_limit=2000000){\n    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"items\");U listed=0;for(auto [p,v]:items){(void)v;listed+=p;}U\
    \ cap=std::min(listed,U(budget)+rebate);\n    if(cap>cap_limit||cap>=std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"checkout table\");\n    std::vector<std::optional<U>> dp(std::size_t(cap)+1);dp[0]=0;for(auto\
    \ [price,val]:items){for(std::size_t k=dp.size();k-->price;)if(dp[k-price]){U\
    \ next=*dp[k-price]+val;if(!dp[k]||next>*dp[k])dp[k]=next;}}\n    RebateShoppingChoice\
    \ out;for(std::size_t k=0;k<dp.size();++k)if(dp[k] && (k<=budget||k>threshold)\
    \ && *dp[k]>out.value)out={*dp[k],k};return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriggeredRebateShopping.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TriggeredRebateShopping.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RebateShoppingChoice{std::uint64_t value=0,listed=0;};\n\
    inline RebateShoppingChoice triggered_rebate_shopping(std::span<const std::pair<std::uint32_t,std::uint32_t>>\
    \ items,std::uint32_t budget,std::uint32_t threshold,std::uint32_t rebate,std::size_t\
    \ cap_limit=2000000){\n    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"items\");U listed=0;for(auto [p,v]:items){(void)v;listed+=p;}U\
    \ cap=std::min(listed,U(budget)+rebate);\n    if(cap>cap_limit||cap>=std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"checkout table\");\n    std::vector<std::optional<U>> dp(std::size_t(cap)+1);dp[0]=0;for(auto\
    \ [price,val]:items){for(std::size_t k=dp.size();k-->price;)if(dp[k-price]){U\
    \ next=*dp[k-price]+val;if(!dp[k]||next>*dp[k])dp[k]=next;}}\n    RebateShoppingChoice\
    \ out;for(std::size_t k=0;k<dp.size();++k)if(dp[k] && (k<=budget||k>threshold)\
    \ && *dp[k]>out.value)out={*dp[k],k};return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TriggeredRebateShopping.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TriggeredRebateShopping.hpp
layout: document
title: "\u9078\u629E\u8CBB\u7528\u306E\u95BE\u5024\u8D85\u904E\u6642\u306B\u5B9A\u984D\
  \u63A7\u9664\u3059\u308B\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
---

各品を高々一度買う。値札総計がしきい値を厳密に超えたときだけ一定額の還元を受け、それ以外は値札通り支払う。 精算後の負担が予算以下になる購入の最大満足度と、その値札総計を求める。

## API

`triggered_rebate_shopping(items,budget,threshold,rebate,cap_limit=2000000)`。各品は（価格,満足度）で非負32ビット。還元で支払が負になるときの実支払は0。満足度同点なら安い値札総計を選ぶ。値札総計DPの上限超過は `length_error`。

~~~cpp
#include "daily/algorithm/TriggeredRebateShopping.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> p{ {1900,8},{150,7} }; auto r=triggered_rebate_shopping(p,1900,2000,200); assert(r.value==15 && r.listed==2050);
}
~~~

## 正当性と計算量

還元の有無を決めるには値札総計が厳密に必要。予算と還元額の和を超す総計は採用不能。それ以下の各総計について単回選択DPを作り、最後に精算後の支払額を判定する。未到達を0点の到達状態と区別し、途中で予算を超えていても消さない。

到達しうる総計上限 $C=\min(\sum p_i,B+R)$ として時間 $O(N(C+1))$、空間 $O(C+1)$。
