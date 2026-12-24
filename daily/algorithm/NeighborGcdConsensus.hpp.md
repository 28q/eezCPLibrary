---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_02.cpp
    title: tests/sequence_transforms/range_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborGcdConsensus.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborGcdConsensus.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborGcdConsensus.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborGcdConsensus.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct GcdNeighborWrite {std::size_t dest,other;};\n//\
    \ Replace one endpoint of an adjacent pair by the gcd of both (positive values).\n\
    inline std::optional<std::vector<GcdNeighborWrite>> neighbor_gcd_consensus(\n\
    \        std::span<const int> p,int target){\n    if(target<=0)return std::nullopt;\n\
    \    if(p.empty())return std::vector<GcdNeighborWrite>{};\n    std::size_t first=p.size(),left=0,right=0,shortest=p.size()+1;int\
    \ all=0;\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]<=0)return\
    \ std::nullopt;\n        all=std::gcd(all,p[i]);if(first==p.size() && p[i]==target)first=i;\n\
    \    }\n    if(all!=target)return std::nullopt;\n    std::vector<int>a(p.begin(),p.end());std::vector<GcdNeighborWrite>\
    \ out;\n    if(first==a.size()){\n        std::vector<std::pair<int,std::size_t>>\
    \ prev,next;\n        for(std::size_t j=0;j<a.size();++j){\n            next.clear();next.emplace_back(a[j],j);\n\
    \            for(auto [g,l]:prev){\n                const auto h=std::gcd(g,a[j]);\n\
    \                if(next.back().first!=h)next.emplace_back(h,l);\n           \
    \ }\n            for(auto [g,l]:next)if(g==target && j-l+1<shortest){shortest=j-l+1;left=l;right=j;}\n\
    \            next.swap(prev);\n        }\n        for(std::size_t i=left;i<right;++i){\n\
    \            a[i+1]=std::gcd(a[i+1],a[i]);out.push_back({i+1,i});\n        }\n\
    \        first=right;\n    }\n    for(std::size_t i=first;i>0;--i)if(a[i-1]!=target){a[i-1]=target;out.push_back({i-1,i});}\n\
    \    for(std::size_t i=first+1;i<a.size();++i)if(a[i]!=target){a[i]=target;out.push_back({i,i-1});}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborGcdConsensus.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborGcdConsensus.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct GcdNeighborWrite {std::size_t dest,other;};\n//\
    \ Replace one endpoint of an adjacent pair by the gcd of both (positive values).\n\
    inline std::optional<std::vector<GcdNeighborWrite>> neighbor_gcd_consensus(\n\
    \        std::span<const int> p,int target){\n    if(target<=0)return std::nullopt;\n\
    \    if(p.empty())return std::vector<GcdNeighborWrite>{};\n    std::size_t first=p.size(),left=0,right=0,shortest=p.size()+1;int\
    \ all=0;\n    for(std::size_t i=0;i<p.size();++i){\n        if(p[i]<=0)return\
    \ std::nullopt;\n        all=std::gcd(all,p[i]);if(first==p.size() && p[i]==target)first=i;\n\
    \    }\n    if(all!=target)return std::nullopt;\n    std::vector<int>a(p.begin(),p.end());std::vector<GcdNeighborWrite>\
    \ out;\n    if(first==a.size()){\n        std::vector<std::pair<int,std::size_t>>\
    \ prev,next;\n        for(std::size_t j=0;j<a.size();++j){\n            next.clear();next.emplace_back(a[j],j);\n\
    \            for(auto [g,l]:prev){\n                const auto h=std::gcd(g,a[j]);\n\
    \                if(next.back().first!=h)next.emplace_back(h,l);\n           \
    \ }\n            for(auto [g,l]:next)if(g==target && j-l+1<shortest){shortest=j-l+1;left=l;right=j;}\n\
    \            next.swap(prev);\n        }\n        for(std::size_t i=left;i<right;++i){\n\
    \            a[i+1]=std::gcd(a[i+1],a[i]);out.push_back({i+1,i});\n        }\n\
    \        first=right;\n    }\n    for(std::size_t i=first;i>0;--i)if(a[i-1]!=target){a[i-1]=target;out.push_back({i-1,i});}\n\
    \    for(std::size_t i=first+1;i<a.size();++i)if(a[i]!=target){a[i]=target;out.push_back({i,i-1});}\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborGcdConsensus.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborGcdConsensus.hpp
layout: document
title: "\u96A3\u63A5\u4E8C\u6570\u306E\u7247\u65B9\u3092 GCD \u306B\u3057\u3066\u4E00\
  \u69D8\u5316\u3059\u308B"
---

隣接する二数の最大公約数で片方を上書きし、正整数列を指定された定数列にする。 最短の上書き先・相手列。

## API

`eez::daily::neighbor_gcd_consensus(p,target)`

全要素と target は正であること。不能・不正値は `std::nullopt`。空列は 0 手。

**計算量：** 最大値のビット長を $B$ とすると $O(NB)$ 回の GCD 計算（各 $O(B)$ 回の剰余演算）。作業用と手順で $O(N+B)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborGcdConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,6,3,4};
    auto a=neighbor_gcd_consensus(p,1);
    assert(a && a->size()==4);
}
~~~

## 成立する理由

全体の GCD は不変であり、目標値に一致する必要がある。目標値の要素が初めからあれば、そこから広げて全ての非一致位置をちょうど一回ずつ直せる。なければ GCD が目標になる最短区間の長さを $L$ とする。目標値の初出には、連続する影響範囲を結ぶ少なくとも $L-1$ 本の境界で操作が必要。その後は残り $N-1$ 点も一度ずつ変える必要がある。最短区間を左から畳み込み、得た一点から左右に伝播すれば達成。各右端の異なる GCD と、それを作れる一番右の左端だけを持つ。

**関連問題：** [LeetCode 2654](https://leetcode.com/problems/minimum-number-of-operations-to-make-all-array-elements-equal-to-1/)（目標値 1）
