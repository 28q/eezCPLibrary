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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedShareGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedShareGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/RankedShareGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedShareGroups.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RankedSharePlan{std::int64_t score=0;std::vector<std::vector<std::size_t>>\
    \ groups;};\ninline RankedSharePlan ranked_share_groups(std::span<const std::int32_t>\
    \ values,std::size_t s,std::size_t r){\n    if(!r||r>s||values.size()%s||values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"group size and rank\");\n    std::vector<std::size_t>\
    \ p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto\
    \ i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});\n    std::size_t\
    \ n=values.size()/s,hi=0,lo=n*r;RankedSharePlan out;out.groups.resize(n);for(auto&g:out.groups){g.reserve(s);for(std::size_t\
    \ i=0;i<r;++i)g.push_back(p[hi++]);out.score+=values[g.back()];for(std::size_t\
    \ i=r;i<s;++i)g.push_back(p[lo++]);}return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedShareGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedShareGroups.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RankedSharePlan{std::int64_t score=0;std::vector<std::vector<std::size_t>>\
    \ groups;};\ninline RankedSharePlan ranked_share_groups(std::span<const std::int32_t>\
    \ values,std::size_t s,std::size_t r){\n    if(!r||r>s||values.size()%s||values.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"group size and rank\");\n    std::vector<std::size_t>\
    \ p(values.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto\
    \ i,auto j){return values[i]!=values[j]?values[i]>values[j]:i<j;});\n    std::size_t\
    \ n=values.size()/s,hi=0,lo=n*r;RankedSharePlan out;out.groups.resize(n);for(auto&g:out.groups){g.reserve(s);for(std::size_t\
    \ i=0;i<r;++i)g.push_back(p[hi++]);out.score+=values[g.back()];for(std::size_t\
    \ i=r;i<s;++i)g.push_back(p[lo++]);}return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedShareGroups.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedShareGroups.hpp
layout: document
title: "\u7B49\u30B5\u30A4\u30BA\u5206\u5272\u306B\u304A\u3051\u308B\u5404\u7D44\u306E\
  \ r \u756A\u76EE\u5024\u306E\u7DCF\u548C\u6700\u5927\u5316"
---

全品を大きさ $s$ の組に分け、各組の価値の降順で $r$ 番目の品を受け取る。 取り分総和の最大値と、実現する組の元添字を求める。

## API

`ranked_share_groups(values,s,r)`。$1\le r\le s$、品数は $s$ の倍数かつ32ビット以内。符号付き32ビット値。返値は最大和 `score` と各組の元添字 `groups`。

~~~cpp
#include "daily/algorithm/RankedShareGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,4,1,2,7,8}; auto g=ranked_share_groups(a,3,2); assert(g.score==9 && g.groups.size()==2);
}
~~~

## 正当性と計算量

全品を降順とする。各組の第 $r$ 位をさらに降順に並べたとき、先頭 $j$ 組にはその $j$ 番目以上の品が少なくとも $jr$ 個必要。従って $j$ 番目は全体の第 $jr$ 位以下。上位を $r$ 個ずつに区切って各組に割り当て、残りの小さい品で $s$ 枠まで埋めれば全上界に同時に達する。

時間 $O(N\log N)$、空間 $O(N)$。
