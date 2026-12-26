---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedOrSingleIncrements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedOrSingleIncrements.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairedOrSingleIncrements.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedOrSingleIncrements.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t,std::uint64_t> paired_increment_equalization(std::span<const\
    \ std::uint32_t> values,std::uint32_t one,std::uint32_t two){\n    using U=std::uint64_t;constexpr\
    \ U lim=std::numeric_limits<U>::max();\n    if(values.empty())return {0,0};\n\
    \    const U n=values.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many values\");\n    const auto [mn_it,mx_it]=std::minmax_element(values.begin(),values.end());const\
    \ U mn=*mn_it,mx=*mx_it;\n    U sum=0;for(auto x:values)sum+=x;const U base=n*mx-sum;\n\
    \    std::optional<std::pair<U,U>> best;\n    auto consider=[&](U target){\n \
    \       U need=base+n*(target-mx),high=target-mn,pairs=two<2*U(one)?std::min(need/2,need-high):0;\n\
    \        U singles=need-2*pairs;if((pairs && two>lim/pairs)||(singles && one>(lim-pairs*two)/singles))return;\n\
    \        auto entry=std::pair{pairs*two+singles*one,target};if(!best||entry<*best)best=entry;\n\
    \    };\n    consider(mx);\n    if(n>2 && two<2*U(one)){\n        U threshold=(sum-2*mn)/(n-2)+((sum-2*mn)%(n-2)!=0);\n\
    \        U t=std::max(mx,threshold);if(t>mx)consider(t-1);consider(t);consider(t+1);\n\
    \    }\n    if(!best)throw std::overflow_error(\"equalization cost\");\n    return\
    \ *best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedOrSingleIncrements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedOrSingleIncrements.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t,std::uint64_t> paired_increment_equalization(std::span<const\
    \ std::uint32_t> values,std::uint32_t one,std::uint32_t two){\n    using U=std::uint64_t;constexpr\
    \ U lim=std::numeric_limits<U>::max();\n    if(values.empty())return {0,0};\n\
    \    const U n=values.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many values\");\n    const auto [mn_it,mx_it]=std::minmax_element(values.begin(),values.end());const\
    \ U mn=*mn_it,mx=*mx_it;\n    U sum=0;for(auto x:values)sum+=x;const U base=n*mx-sum;\n\
    \    std::optional<std::pair<U,U>> best;\n    auto consider=[&](U target){\n \
    \       U need=base+n*(target-mx),high=target-mn,pairs=two<2*U(one)?std::min(need/2,need-high):0;\n\
    \        U singles=need-2*pairs;if((pairs && two>lim/pairs)||(singles && one>(lim-pairs*two)/singles))return;\n\
    \        auto entry=std::pair{pairs*two+singles*one,target};if(!best||entry<*best)best=entry;\n\
    \    };\n    consider(mx);\n    if(n>2 && two<2*U(one)){\n        U threshold=(sum-2*mn)/(n-2)+((sum-2*mn)%(n-2)!=0);\n\
    \        U t=std::max(mx,threshold);if(t>mx)consider(t-1);consider(t);consider(t+1);\n\
    \    }\n    if(!best)throw std::overflow_error(\"equalization cost\");\n    return\
    \ *best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairedOrSingleIncrements.hpp
  requiredBy:
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedOrSingleIncrements.hpp
layout: document
title: "\u5358\u72EC\u3068\u4E8C\u4EBA\u540C\u6642\u306E\u52A0\u7B97\u3092\u4F7F\u3044\
  \u6700\u5C0F\u8CBB\u7528\u3067\u5168\u5024\u3092\u305D\u308D\u3048\u308B"
---

一つの値を 1 増やす費用を $u$、異なる二つの値をそれぞれ 1 増やす費用を $v$ とする。目標値は自由。 全部が同じ値になる最小費用と、省略できない場合がある初期最大値を超えた目標も求める。

## API

`paired_increment_equalization(values,one,two)` は `(cost,target)`。空の場合は `(0,0)`。入力値・費用は非負32ビット、要素数は $2^{32}-1$ 以下。最適費用が64ビット超なら `overflow_error`。

~~~cpp
#include "daily/algorithm/PairedOrSingleIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,3,3}; auto p=paired_increment_equalization(a,10,1); assert(p.first==6 && p.second==6);
}
~~~

## 正当性と計算量

目標 $t$ で総不足を $S$、最大不足を $H$ とする。同時加算を組める最大対数は $\min(\lfloor S/2\rfloor,S-H)$。最大山が余るときは他の全不足とその山を組む。それ以外は最大 2 山から 1 個ずつ取れば、残数 1 以下まで続けられる。$v\ge2u$ のときは単独だけでよい。$v<2u$ で $2H>S$ の領域では費用は $t$ の一次式。均衡領域では $t$ を 2 増やすと偶奇が同じで費用は減らない。従って初期最大値と境界の前後を調べればよい。$N\le2$ は同時加算が差を改善しない。

時間 $O(N)$、追加空間 $O(1)$。
