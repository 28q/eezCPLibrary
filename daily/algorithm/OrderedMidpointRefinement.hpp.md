---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_04.cpp
    title: tests/sequence_transforms/range_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMidpointRefinement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMidpointRefinement.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedMidpointRefinement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMidpointRefinement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MidpointInsert{int left,right,value;};\n// Insert the EXACT integer\
    \ midpoint between adjacent coordinates, preserving old points.\ninline std::optional<std::vector<MidpointInsert>>\
    \ ordered_midpoint_refinement(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    auto strict=[](auto a){for(std::size_t i=1;i<a.size();++i)if(a[i-1]>=a[i])return\
    \ false;return true;};\n    if(!strict(p) || !strict(q) || q.size()<p.size())return\
    \ std::nullopt;\n    if(!p.size())return q.empty()?std::optional{std::vector<MidpointInsert>{}}:std::nullopt;\n\
    \    if(p.front()!=q.front() || p.back()!=q.back())return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ tasks;std::size_t j=0;\n    for(std::size_t i=1;i<p.size();++i){\n        const\
    \ auto old=j;while(j<q.size() && q[j]<p[i])++j;\n        if(j==q.size() || q[j]!=p[i])return\
    \ std::nullopt;\n        tasks.emplace_back(old,j);\n    }\n    std::vector<MidpointInsert>\
    \ steps;\n    while(!tasks.empty()){\n        auto [l,r]=tasks.back();tasks.pop_back();if(r-l==1)continue;\n\
    \        const auto sum=std::int64_t(q[l])+q[r];if(sum%2)return std::nullopt;\n\
    \        const int x=int(sum/2);auto it=std::lower_bound(q.begin()+l+1,q.begin()+r,x);\n\
    \        if(it==q.begin()+r || *it!=x)return std::nullopt;\n        const auto\
    \ mid=std::size_t(it-q.begin());steps.push_back({q[l],q[r],x});\n        tasks.emplace_back(l,mid);tasks.emplace_back(mid,r);\n\
    \    }\n    return steps;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMidpointRefinement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMidpointRefinement.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MidpointInsert{int left,right,value;};\n// Insert the EXACT integer\
    \ midpoint between adjacent coordinates, preserving old points.\ninline std::optional<std::vector<MidpointInsert>>\
    \ ordered_midpoint_refinement(\n        std::span<const int> p,std::span<const\
    \ int> q){\n    auto strict=[](auto a){for(std::size_t i=1;i<a.size();++i)if(a[i-1]>=a[i])return\
    \ false;return true;};\n    if(!strict(p) || !strict(q) || q.size()<p.size())return\
    \ std::nullopt;\n    if(!p.size())return q.empty()?std::optional{std::vector<MidpointInsert>{}}:std::nullopt;\n\
    \    if(p.front()!=q.front() || p.back()!=q.back())return std::nullopt;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ tasks;std::size_t j=0;\n    for(std::size_t i=1;i<p.size();++i){\n        const\
    \ auto old=j;while(j<q.size() && q[j]<p[i])++j;\n        if(j==q.size() || q[j]!=p[i])return\
    \ std::nullopt;\n        tasks.emplace_back(old,j);\n    }\n    std::vector<MidpointInsert>\
    \ steps;\n    while(!tasks.empty()){\n        auto [l,r]=tasks.back();tasks.pop_back();if(r-l==1)continue;\n\
    \        const auto sum=std::int64_t(q[l])+q[r];if(sum%2)return std::nullopt;\n\
    \        const int x=int(sum/2);auto it=std::lower_bound(q.begin()+l+1,q.begin()+r,x);\n\
    \        if(it==q.begin()+r || *it!=x)return std::nullopt;\n        const auto\
    \ mid=std::size_t(it-q.begin());steps.push_back({q[l],q[r],x});\n        tasks.emplace_back(l,mid);tasks.emplace_back(mid,r);\n\
    \    }\n    return steps;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedMidpointRefinement.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedMidpointRefinement.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u4E8C\u6574\u6570\u306E\u3061\u3087\u3046\u3069\u4E2D\
  \u70B9\u3092\u633F\u5165\u3059\u308B"
---

狭義増加列の隣接する二座標の整数中点だけを挿入して、目標の狭義増加列を作る。 挿入時に隣接する二点と新座標。

## API

`eez::daily::ordered_midpoint_refinement(p,q)`

両端や既存の点は消えず、奇数和の中点は挿入できない。同じ座標の重複は認めない。長さは q が長くてもよい。不能・不正は `std::nullopt`。

**計算量：** 初期長 $N$、目標長 $M$ として $O(N+M\log(M+1))$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedMidpointRefinement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-4,4},q{-4,-2,0,4};
    auto a=ordered_midpoint_refinement(p,q);
    assert(a && a->size()==2 && a->front().value==0);
}
~~~

## 成立する理由

元の点は最終列に順に残り、元の各隙間は独立に細分化される。一つ以上の新しい点がある隙間に最初に入る点は強制された中点。それが目標列にあるかを二分探索し、左右それぞれで繰り返す。全ての挿入が目的の点そのものなので、成功時の手数は差 $M-N$。
