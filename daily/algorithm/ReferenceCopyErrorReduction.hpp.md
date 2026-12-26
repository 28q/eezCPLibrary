---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReferenceCopyErrorReduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReferenceCopyErrorReduction.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReferenceCopyErrorReduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReferenceCopyErrorReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ReferenceCopyPlan{std::uint64_t\
    \ error;std::vector<std::pair<std::size_t,std::int32_t>> copies;};\ninline ReferenceCopyPlan\
    \ reduce_by_reference_copy(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ pairs,std::span<const std::int32_t> references,std::size_t k){\n    using I=std::int32_t;using\
    \ U=std::uint64_t;std::vector<I> catalog(references.begin(),references.end());std::sort(catalog.begin(),catalog.end());\n\
    \    std::vector<std::tuple<U,std::size_t,I>> gains;ReferenceCopyPlan plan{0,{}};\n\
    \    auto distance=[](I x,I y)->U{auto s=std::int64_t(x)-y;return s<0?-s:s;};\n\
    \    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];U loss=distance(a,b);\n\
    \        if(loss>std::numeric_limits<U>::max()-plan.error)throw std::overflow_error(\"\
    initial error\");\n        plan.error+=loss;I best=a;auto it=std::lower_bound(catalog.begin(),catalog.end(),b);\n\
    \        if(it!=catalog.end() && distance(*it,b)<distance(best,b))best=*it;\n\
    \        if(it!=catalog.begin() && distance(*(it-1),b)<distance(best,b))best=*(it-1);\n\
    \        U gain=loss-distance(best,b);if(gain)gains.emplace_back(gain,i,best);\n\
    \    }\n    std::sort(gains.rbegin(),gains.rend());\n    for(std::size_t j=0;j<std::min(k,gains.size());++j){auto\
    \ [gain,i,v]=gains[j];plan.error-=gain;plan.copies.emplace_back(i,v);}\n    return\
    \ plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReferenceCopyErrorReduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReferenceCopyErrorReduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct ReferenceCopyPlan{std::uint64_t\
    \ error;std::vector<std::pair<std::size_t,std::int32_t>> copies;};\ninline ReferenceCopyPlan\
    \ reduce_by_reference_copy(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ pairs,std::span<const std::int32_t> references,std::size_t k){\n    using I=std::int32_t;using\
    \ U=std::uint64_t;std::vector<I> catalog(references.begin(),references.end());std::sort(catalog.begin(),catalog.end());\n\
    \    std::vector<std::tuple<U,std::size_t,I>> gains;ReferenceCopyPlan plan{0,{}};\n\
    \    auto distance=[](I x,I y)->U{auto s=std::int64_t(x)-y;return s<0?-s:s;};\n\
    \    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];U loss=distance(a,b);\n\
    \        if(loss>std::numeric_limits<U>::max()-plan.error)throw std::overflow_error(\"\
    initial error\");\n        plan.error+=loss;I best=a;auto it=std::lower_bound(catalog.begin(),catalog.end(),b);\n\
    \        if(it!=catalog.end() && distance(*it,b)<distance(best,b))best=*it;\n\
    \        if(it!=catalog.begin() && distance(*(it-1),b)<distance(best,b))best=*(it-1);\n\
    \        U gain=loss-distance(best,b);if(gain)gains.emplace_back(gain,i,best);\n\
    \    }\n    std::sort(gains.rbegin(),gains.rend());\n    for(std::size_t j=0;j<std::min(k,gains.size());++j){auto\
    \ [gain,i,v]=gains[j];plan.error-=gain;plan.copies.emplace_back(i,v);}\n    return\
    \ plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReferenceCopyErrorReduction.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReferenceCopyErrorReduction.hpp
layout: document
title: "\u5171\u901A\u306E\u53C2\u7167\u5024\u304B\u3089\u8907\u88FD\u3057\u3066\u7D76\
  \u5BFE\u8AA4\u5DEE\u306E\u7DCF\u548C\u3092\u4E0B\u3052\u308B"
---

入力組 $(a_i,b_i)$ と参照値の袋が与えられる。高々 $K$ 個の $a_i$ を袋の値で上書きでき、同じ参照値の複製回数に制限はない。 置換後の絶対差和の最小値と、使う参照値・位置を求める。

## API

`reduce_by_reference_copy(pairs,references,k)` は `error` と `copies`（位置、置換後の値）を返す。32ビット符号付き。初期の絶対差和は64ビット以内。LC1818 では元の $a$ を参照袋に使い、$K=1$。

~~~cpp
#include "daily/algorithm/ReferenceCopyErrorReduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,2},{7,3},{5,5} }; std::vector<std::int32_t> r{1,7,5};
    auto p=reduce_by_reference_copy(a,r,1); assert(p.error==3 && p.copies.size()==1);
}
~~~

## 正当性と計算量

各位置での最良の参照値は、整列した参照袋で目標値をはさむ二つのいずれか。複製回数に制限がないため位置同士は干渉せず、得られる正の改善量の大きい順に高々 $K$ 個を選ぶのが最適。

位置数 $N$・参照数 $M$ として時間 $O(M\log M+N\log(M+2)+N\log N)$、空間 $O(N+M)$。
