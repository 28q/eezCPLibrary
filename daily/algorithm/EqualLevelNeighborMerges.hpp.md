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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLevelNeighborMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualLevelNeighborMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualLevelNeighborMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLevelNeighborMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EqualLevelMerge {std::size_t left,split,right;int\
    \ result;};\n// Replace adjacent equal x,x by x+1. Return postorder merges in\
    \ original spans.\n// Explicit cell budget guards the exact algorithm; exceeding\
    \ it is not impossibility.\ninline std::optional<std::vector<EqualLevelMerge>>\
    \ equal_level_neighbor_merges(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t max_states=16'000'000){\n    const auto n=p.size();if(q.size()>n\
    \ || (q.empty() && n))return std::nullopt;\n    if(!n)return std::vector<EqualLevelMerge>{};\n\
    \    const int mx=*std::max_element(q.begin(),q.end());\n    if(*std::max_element(p.begin(),p.end())>mx)return\
    \ std::nullopt;\n    std::vector<std::vector<std::size_t>> end(n);std::size_t\
    \ used=0;\n    auto get=[&](std::size_t i,int h) {\n        if(i>=n || h<p[i])return\
    \ std::size_t(0);\n        const auto k=std::uint64_t(std::int64_t(h)-p[i]);\n\
    \        return k>=end[i].size()?std::size_t(0):end[i][std::size_t(k)];\n    };\n\
    \    for(std::size_t i=n;i--;){\n        std::size_t r=i+1;int h=p[i];\n     \
    \   for(;;){\n            if(used==max_states)throw std::length_error(\"equal-level\
    \ merge reach table budget\");\n            ++used;end[i].push_back(r);if(h==mx)break;\n\
    \            const auto s=get(r,h);if(!s)break;\n            ++h;r=s;\n      \
    \  }\n    }\n    struct Frame{std::size_t i;int h;bool finish;};\n    std::vector<Frame>\
    \ roots,stack;std::size_t i=0;\n    for(int h:q){\n        const auto r=get(i,h);if(!r)return\
    \ std::nullopt;\n        roots.push_back({i,h,false});i=r;\n    }\n    if(i!=n)return\
    \ std::nullopt;\n    std::vector<EqualLevelMerge> ans;\n    for(auto start:roots){\n\
    \        stack.push_back(start);\n        while(!stack.empty()){\n           \
    \ auto [l,h,finish]=stack.back();stack.pop_back();if(h==p[l])continue;\n     \
    \       const auto mid=get(l,h-1);\n            if(finish){ans.push_back({l,mid,get(l,h),h});continue;}\n\
    \            stack.push_back({l,h,true});stack.push_back({mid,h-1,false});stack.push_back({l,h-1,false});\n\
    \        }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualLevelNeighborMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLevelNeighborMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EqualLevelMerge {std::size_t left,split,right;int\
    \ result;};\n// Replace adjacent equal x,x by x+1. Return postorder merges in\
    \ original spans.\n// Explicit cell budget guards the exact algorithm; exceeding\
    \ it is not impossibility.\ninline std::optional<std::vector<EqualLevelMerge>>\
    \ equal_level_neighbor_merges(\n        std::span<const int> p,std::span<const\
    \ int> q,std::size_t max_states=16'000'000){\n    const auto n=p.size();if(q.size()>n\
    \ || (q.empty() && n))return std::nullopt;\n    if(!n)return std::vector<EqualLevelMerge>{};\n\
    \    const int mx=*std::max_element(q.begin(),q.end());\n    if(*std::max_element(p.begin(),p.end())>mx)return\
    \ std::nullopt;\n    std::vector<std::vector<std::size_t>> end(n);std::size_t\
    \ used=0;\n    auto get=[&](std::size_t i,int h) {\n        if(i>=n || h<p[i])return\
    \ std::size_t(0);\n        const auto k=std::uint64_t(std::int64_t(h)-p[i]);\n\
    \        return k>=end[i].size()?std::size_t(0):end[i][std::size_t(k)];\n    };\n\
    \    for(std::size_t i=n;i--;){\n        std::size_t r=i+1;int h=p[i];\n     \
    \   for(;;){\n            if(used==max_states)throw std::length_error(\"equal-level\
    \ merge reach table budget\");\n            ++used;end[i].push_back(r);if(h==mx)break;\n\
    \            const auto s=get(r,h);if(!s)break;\n            ++h;r=s;\n      \
    \  }\n    }\n    struct Frame{std::size_t i;int h;bool finish;};\n    std::vector<Frame>\
    \ roots,stack;std::size_t i=0;\n    for(int h:q){\n        const auto r=get(i,h);if(!r)return\
    \ std::nullopt;\n        roots.push_back({i,h,false});i=r;\n    }\n    if(i!=n)return\
    \ std::nullopt;\n    std::vector<EqualLevelMerge> ans;\n    for(auto start:roots){\n\
    \        stack.push_back(start);\n        while(!stack.empty()){\n           \
    \ auto [l,h,finish]=stack.back();stack.pop_back();if(h==p[l])continue;\n     \
    \       const auto mid=get(l,h-1);\n            if(finish){ans.push_back({l,mid,get(l,h),h});continue;}\n\
    \            stack.push_back({l,h,true});stack.push_back({mid,h-1,false});stack.push_back({l,h-1,false});\n\
    \        }\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualLevelNeighborMerges.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualLevelNeighborMerges.hpp
layout: document
title: "\u540C\u3058\u5024\u306E\u96A3\u63A5\u4E8C\u8981\u7D20\u3092\u4E00\u6BB5\u4E0A\
  \u3078\u4F75\u5408\u3059\u308B"
---

隣接する x, x を一要素 x+1 に置き換えて指定した列に一致できるかを求める。 元の区間を使う併合証明。回数は N−M。

## API

`eez::daily::equal_level_neighbor_merges(p,q,max_states)`

各手は元の [left,split), [split,right) を result に併合する。既定予算は 16,000,000 セル。予算超過は `std::length_error` であり、到達不能の `std::nullopt` と区別する。負のレベルも可。

**計算量：** 記録した (左端,値) の個数を $S$ として $O(N+M+S)$ 時間、$O(N+S)$ 空間。$S$ の粗い上界は $O(N^2)$。

## 使用例

~~~cpp
#include "daily/algorithm/EqualLevelNeighborMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,2,4}, q{3,4};
    auto a=equal_level_neighbor_merges(p,q);
    assert(a && a->size()==2 && a->back().result==3);
}
~~~

## 成立する理由

値 $h$ に重み $2^h$ を割り当てると併合は重みを保存する。正の重みを足すので、固定した左端と結果の値に対し右端は高々一つ（重みの数値計算は不要）。左端 $i$ のレベル $P_i$ は単一要素。$h+1$ は、$i$ から $h$ を作った直後にもう一つ $h$ を続けられるときだけ作れる。右から表を作り、目標を先頭から一意に切り分け、再帰を使わず併合を復元する。

**関連問題：** [USACO 262144](https://usaco.org/index.php?page=viewproblem2&cpid=648) と同じ局所操作。元問題は任意の連続部分から最大レベルを作る別の目的。
