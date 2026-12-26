---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingApprovalQuotas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingApprovalQuotas.hpp
  bundledCode: "#line 2 \"daily/algorithm/OverlappingApprovalQuotas.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingApprovalQuotas.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ApprovalItem { std::uint32_t cost; bool first,second;\
    \ };\ninline std::optional<std::uint64_t> minimum_approval_quota_cost(std::span<const\
    \ ApprovalItem> items, std::uint32_t a, std::uint32_t b) {\n    if (items.size()>=std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many candidates\");\n    std::vector<std::uint64_t>\
    \ f{0},s{0},both{0};\n    for(auto [c,x,y]:items) if(x||y) (x&&y?both:x?f:s).push_back(c);\n\
    \    for(auto* v:{&f,&s,&both}){\n        std::sort(v->begin()+1,v->end());\n\
    \        for(std::size_t i=1;i<v->size();++i) (*v)[i]+=(*v)[i-1];\n    }\n   \
    \ std::optional<std::uint64_t> ans;\n    for(std::size_t x=0;x<both.size();++x){\n\
    \        const std::size_t i=x<a?a-x:0,j=x<b?b-x:0;\n        if(i>=f.size()||j>=s.size())\
    \ continue;\n        auto sum=both[x]+f[i]+s[j];\n        if(!ans||sum<*ans) ans=sum;\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingApprovalQuotas.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingApprovalQuotas.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ApprovalItem { std::uint32_t cost; bool first,second;\
    \ };\ninline std::optional<std::uint64_t> minimum_approval_quota_cost(std::span<const\
    \ ApprovalItem> items, std::uint32_t a, std::uint32_t b) {\n    if (items.size()>=std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many candidates\");\n    std::vector<std::uint64_t>\
    \ f{0},s{0},both{0};\n    for(auto [c,x,y]:items) if(x||y) (x&&y?both:x?f:s).push_back(c);\n\
    \    for(auto* v:{&f,&s,&both}){\n        std::sort(v->begin()+1,v->end());\n\
    \        for(std::size_t i=1;i<v->size();++i) (*v)[i]+=(*v)[i-1];\n    }\n   \
    \ std::optional<std::uint64_t> ans;\n    for(std::size_t x=0;x<both.size();++x){\n\
    \        const std::size_t i=x<a?a-x:0,j=x<b?b-x:0;\n        if(i>=f.size()||j>=s.size())\
    \ continue;\n        auto sum=both[x]+f[i]+s[j];\n        if(!ans||sum<*ans) ans=sum;\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OverlappingApprovalQuotas.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OverlappingApprovalQuotas.hpp
layout: document
title: "\u4E8C\u4EBA\u306E\u652F\u6301\u4EF6\u6570\u3092\u6E80\u305F\u3059\u54C1\u3092\
  \u5171\u901A\u306E\u4E88\u7B97\u304B\u3089\u9078\u3076"
---

各候補に非負費用と、それぞれの人が支持するかを表す 2 個の印がある。両者が支持する品は両者の必要件数に数える。 両者の指定下限を同時に満たす最小総費用を求める。

## API

`minimum_approval_quota_cost(items, a, b)`。項目 `ApprovalItem{cost,first,second}` を高々一度選ぶ。下限は別々でよい。不可能なら `nullopt`。非負32ビット費用、項目数は $2^{32}-1$ 未満。

~~~cpp
#include "daily/algorithm/OverlappingApprovalQuotas.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ApprovalItem> v{ {5,true,true}, {1,true,false}, {3,false,true} };
    assert(minimum_approval_quota_cost(v,1,1)==4);
}
~~~

## 正当性と計算量

両者が支持する品をちょうど $x$ 個買うと固定する。残りは片方専用の品をそれぞれ下限に足りない個数だけ安い順に買うのが最良。非負費用なのでどちらも支持しない品や過剰な専用品は不要。全 $x$ の最小を取る。

候補数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
