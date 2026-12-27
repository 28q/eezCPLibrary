---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedCompletionDishes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedCompletionDishes.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedCompletionDishes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedCompletionDishes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CompletionDishes{std::uint64_t score=0;std::vector<std::size_t>\
    \ order;};\ninline CompletionDishes weighted_completion_dishes(std::span<const\
    \ std::int32_t> values){\n    using U=std::uint64_t;if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"dish count\");std::vector<std::size_t> p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));\n\
    \    std::sort(p.begin(),p.end(),[&](auto i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});\n\
    \    CompletionDishes out;std::int64_t pref=0;for(auto i:p){pref+=values[i];if(pref<=0)break;if(U(pref)>std::numeric_limits<U>::max()-out.score)throw\
    \ std::overflow_error(\"dish score\");out.score+=U(pref);out.order.push_back(i);}\n\
    \    std::reverse(out.order.begin(),out.order.end());return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedCompletionDishes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedCompletionDishes.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct CompletionDishes{std::uint64_t score=0;std::vector<std::size_t>\
    \ order;};\ninline CompletionDishes weighted_completion_dishes(std::span<const\
    \ std::int32_t> values){\n    using U=std::uint64_t;if(values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"dish count\");std::vector<std::size_t> p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));\n\
    \    std::sort(p.begin(),p.end(),[&](auto i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});\n\
    \    CompletionDishes out;std::int64_t pref=0;for(auto i:p){pref+=values[i];if(pref<=0)break;if(U(pref)>std::numeric_limits<U>::max()-out.score)throw\
    \ std::overflow_error(\"dish score\");out.score+=U(pref);out.order.push_back(i);}\n\
    \    std::reverse(out.order.begin(),out.order.end());return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedCompletionDishes.hpp
  requiredBy:
  - tests/multiset_expansion_10_samples.cpp
  - tests/multiset_expansion_10.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedCompletionDishes.hpp
layout: document
title: "\u6599\u7406\u306E\u63A1\u7528\u3068\u8ABF\u7406\u9806\u3092\u9078\u3073\u65E5\
  \u9806\u3067\u91CD\u307F\u4ED8\u3051\u3057\u305F\u6E80\u8DB3\u5EA6\u3092\u6700\u5927\
  \u306B\u3059\u308B"
---

各料理は一日かかり、採用しないこともできる。空き日なしで料理を順に作ると、$t$ 日目の寄与は $t$ とその料理の満足度の積になる。 最大の満足度総和と実現する料理の元添字順を求める。

## API

`weighted_completion_dishes(values)` は `score,order` を返す。満足度は符号付き32ビット、件数は32ビット以内。最大値が64ビットを超す場合は `overflow_error`。

~~~cpp
#include "daily/algorithm/WeightedCompletionDishes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-1,-8,0,5,-9}; auto r=weighted_completion_dishes(a); assert(r.score==14 && r.order.size()==3);
}
~~~

## 正当性と計算量

使う件数を固定すると大きい満足度からその件数を採用すべきで、調理は小さい順が最適（隣接交換）。大きい順に候補を前に追加すると既存の調理が一日ずつ遅れるので、点数の増分は新しい接尾辞全体の満足度和。これが正でなくなった後は、それ以下の候補を足しても改善しない。

時間 $O(N\log N)$、空間 $O(N)$。
