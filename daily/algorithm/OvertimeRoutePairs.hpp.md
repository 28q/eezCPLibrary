---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OvertimeRoutePairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OvertimeRoutePairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/OvertimeRoutePairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OvertimeRoutePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct OvertimeRoutePlan{std::uint64_t excess=0;std::vector<std::size_t>\
    \ evening_at_morning;};\ninline OvertimeRoutePlan overtime_route_pairs(std::span<const\
    \ std::uint32_t>a,std::span<const std::uint32_t>b,std::uint64_t d){\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"equal shift counts\");\n    std::vector<std::size_t>x(a.size()),y(b.size());std::iota(x.begin(),x.end(),std::size_t(0));std::iota(y.begin(),y.end(),std::size_t(0));std::sort(x.begin(),x.end(),[&](auto\
    \ i,auto j){return a[i]<a[j];});std::sort(y.begin(),y.end(),[&](auto i,auto j){return\
    \ b[i]>b[j];});\n    OvertimeRoutePlan v{0,std::vector<std::size_t>(a.size())};for(std::size_t\
    \ k=0;k<x.size();++k){auto i=x[k],j=y[k];v.evening_at_morning[i]=j;auto s=std::uint64_t(a[i])+b[j];if(s>d){if(s-d>std::numeric_limits<std::uint64_t>::max()-v.excess)throw\
    \ std::overflow_error(\"total overtime\");v.excess+=s-d;}}return v;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OvertimeRoutePairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OvertimeRoutePairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct OvertimeRoutePlan{std::uint64_t excess=0;std::vector<std::size_t>\
    \ evening_at_morning;};\ninline OvertimeRoutePlan overtime_route_pairs(std::span<const\
    \ std::uint32_t>a,std::span<const std::uint32_t>b,std::uint64_t d){\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"equal shift counts\");\n    std::vector<std::size_t>x(a.size()),y(b.size());std::iota(x.begin(),x.end(),std::size_t(0));std::iota(y.begin(),y.end(),std::size_t(0));std::sort(x.begin(),x.end(),[&](auto\
    \ i,auto j){return a[i]<a[j];});std::sort(y.begin(),y.end(),[&](auto i,auto j){return\
    \ b[i]>b[j];});\n    OvertimeRoutePlan v{0,std::vector<std::size_t>(a.size())};for(std::size_t\
    \ k=0;k<x.size();++k){auto i=x[k],j=y[k];v.evening_at_morning[i]=j;auto s=std::uint64_t(a[i])+b[j];if(s>d){if(s-d>std::numeric_limits<std::uint64_t>::max()-v.excess)throw\
    \ std::overflow_error(\"total overtime\");v.excess+=s-d;}}return v;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OvertimeRoutePairs.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OvertimeRoutePairs.hpp
layout: document
title: "\u5348\u524D\u30FB\u5348\u5F8C\u306E\u52E4\u52D9\u3092\u4E00\u5BFE\u4E00\u3067\
  \u5272\u308A\u5F53\u3066\u3001\u5B9A\u6642\u3092\u8D85\u3048\u308B\u6642\u9593\u306E\
  \u5408\u8A08\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

午前と午後に同数の勤務がある。各人の担当が一つずつになるよう組み合わせ、二勤務の合計が定時 $D$ を超えた分だけ時間外とする。 最小の時間外合計と、午前ごとの午後番号を返す。

## API

`overtime_route_pairs(morning,evening,limit)`。勤務長は非負32ビット、定時は非負64ビット。正解が64ビットを超すときは例外。

~~~cpp
#include "daily/algorithm/OvertimeRoutePairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,8},b{2,10}; assert(overtime_route_pairs(a,b,10).excess==1);
}
~~~

## 正当性と計算量

$f(x)=\max(0,x-D)$ の増分は $x$ に対して非減少。長い午前に長い午後、短い午前に短い午後を割り当てていたら、午後同士を交換して超過合計が増えることはない。逆順になるまで交換してよい。

時間 $O(N\log N)$、空間 $O(N)$。
