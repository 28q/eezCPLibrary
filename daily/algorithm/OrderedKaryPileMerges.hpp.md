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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedKaryPileMerges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedKaryPileMerges.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedKaryPileMerges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedKaryPileMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct KaryPileMerge {std::size_t left,right;}; // [left,right)\
    \ original cells\nstruct KaryPileMergeAnswer {std::int64_t cost;std::vector<KaryPileMerge>\
    \ merges;};\n// Merge exactly k consecutive piles to their sum; charge that sum\
    \ each time.\n// Source/target masses are strictly positive, so final blocks have\
    \ unique cuts.\ninline std::optional<KaryPileMergeAnswer> ordered_kary_pile_merges(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t\
    \ block_limit=400){\n    if(k<2)return std::nullopt;\n    for(int h:p)if(h<=0)return\
    \ std::nullopt;\n    for(int h:q)if(h<=0)return std::nullopt;\n    KaryPileMergeAnswer\
    \ ans{0,{}};std::size_t pos=0;\n    for(int goal:q){\n        const auto start=pos;std::int64_t\
    \ mass=0;\n        while(pos<p.size() && mass<goal)mass+=p[pos++];\n        if(mass!=goal)return\
    \ std::nullopt;\n        const auto n=pos-start;if(n==1)continue;\n        if(k>n\
    \ || (n-1)%(k-1))return std::nullopt;\n        if(n>block_limit || n>20000)throw\
    \ std::length_error(\"pile merge block DP budget\");\n        std::vector<std::int64_t>\
    \ sums(n+1),cost(n*n);std::vector<std::size_t> split(n*n);\n        for(std::size_t\
    \ i=0;i<n;++i)sums[i+1]=sums[i]+p[start+i];\n        for(std::size_t len=2;len<=n;++len)for(std::size_t\
    \ l=0;l+len<=n;++l){\n            const auto r=l+len-1;auto best=std::numeric_limits<std::int64_t>::max();\n\
    \            for(std::size_t m=l;m<r;m+=k-1){\n                auto x=cost[l*n+m]+cost[(m+1)*n+r];if(x<best){best=x;split[l*n+r]=m;}\n\
    \            }\n            cost[l*n+r]=best+((len-1)%(k-1)==0?sums[r+1]-sums[l]:0);\n\
    \        }\n        if(ans.cost>std::numeric_limits<std::int64_t>::max()-cost[n-1])throw\
    \ std::overflow_error(\"merge cost overflow\");\n        ans.cost+=cost[n-1];\n\
    \        struct Frame{std::size_t l,r;bool end;};std::vector<Frame> todo;todo.push_back({0,n-1,false});\n\
    \        while(!todo.empty()){\n            auto [l,r,end]=todo.back();todo.pop_back();if(l==r)continue;\n\
    \            if(end){if((r-l)%(k-1)==0)ans.merges.push_back({start+l,start+r+1});continue;}\n\
    \            auto m=split[l*n+r];todo.push_back({l,r,true});todo.push_back({m+1,r,false});todo.push_back({l,m,false});\n\
    \        }\n    }\n    return pos==p.size()?std::optional{ans}:std::nullopt;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedKaryPileMerges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedKaryPileMerges.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct KaryPileMerge {std::size_t left,right;}; // [left,right)\
    \ original cells\nstruct KaryPileMergeAnswer {std::int64_t cost;std::vector<KaryPileMerge>\
    \ merges;};\n// Merge exactly k consecutive piles to their sum; charge that sum\
    \ each time.\n// Source/target masses are strictly positive, so final blocks have\
    \ unique cuts.\ninline std::optional<KaryPileMergeAnswer> ordered_kary_pile_merges(\n\
    \        std::span<const int> p,std::span<const int> q,std::size_t k,std::size_t\
    \ block_limit=400){\n    if(k<2)return std::nullopt;\n    for(int h:p)if(h<=0)return\
    \ std::nullopt;\n    for(int h:q)if(h<=0)return std::nullopt;\n    KaryPileMergeAnswer\
    \ ans{0,{}};std::size_t pos=0;\n    for(int goal:q){\n        const auto start=pos;std::int64_t\
    \ mass=0;\n        while(pos<p.size() && mass<goal)mass+=p[pos++];\n        if(mass!=goal)return\
    \ std::nullopt;\n        const auto n=pos-start;if(n==1)continue;\n        if(k>n\
    \ || (n-1)%(k-1))return std::nullopt;\n        if(n>block_limit || n>20000)throw\
    \ std::length_error(\"pile merge block DP budget\");\n        std::vector<std::int64_t>\
    \ sums(n+1),cost(n*n);std::vector<std::size_t> split(n*n);\n        for(std::size_t\
    \ i=0;i<n;++i)sums[i+1]=sums[i]+p[start+i];\n        for(std::size_t len=2;len<=n;++len)for(std::size_t\
    \ l=0;l+len<=n;++l){\n            const auto r=l+len-1;auto best=std::numeric_limits<std::int64_t>::max();\n\
    \            for(std::size_t m=l;m<r;m+=k-1){\n                auto x=cost[l*n+m]+cost[(m+1)*n+r];if(x<best){best=x;split[l*n+r]=m;}\n\
    \            }\n            cost[l*n+r]=best+((len-1)%(k-1)==0?sums[r+1]-sums[l]:0);\n\
    \        }\n        if(ans.cost>std::numeric_limits<std::int64_t>::max()-cost[n-1])throw\
    \ std::overflow_error(\"merge cost overflow\");\n        ans.cost+=cost[n-1];\n\
    \        struct Frame{std::size_t l,r;bool end;};std::vector<Frame> todo;todo.push_back({0,n-1,false});\n\
    \        while(!todo.empty()){\n            auto [l,r,end]=todo.back();todo.pop_back();if(l==r)continue;\n\
    \            if(end){if((r-l)%(k-1)==0)ans.merges.push_back({start+l,start+r+1});continue;}\n\
    \            auto m=split[l*n+r];todo.push_back({l,r,true});todo.push_back({m+1,r,false});todo.push_back({l,m,false});\n\
    \        }\n    }\n    return pos==p.size()?std::optional{ans}:std::nullopt;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedKaryPileMerges.hpp
  requiredBy:
  - tests/sequence_transforms/range_04.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedKaryPileMerges.hpp
layout: document
title: "\u9023\u7D9A K \u9805\u3092\u548C1\u9805\u306B\u7E2E\u7D04\u3059\u308B\u6700\
  \u5C0F\u8CBB\u7528"
---

正整数列のちょうど K 項の連続区間をその総和1項に置換できる。各操作の費用をその総和とし、指定列に変換する最小費用を求める。 最小総費用と元区間による合流順。

## API

`eez::daily::ordered_kary_pile_merges(p,q,k,block_limit)`

K≥2。正の質量により目標各山に対応する元区間は一意。各区間長の DP 上限は既定 400、絶対上限 20000。上限超過は `std::length_error`、費用型の超過は `std::overflow_error`、不正・不能は `std::nullopt`。

**計算量：** 目標群の長さを $s_j$ として $O(N+M+\sum_j(s_j^2+s_j^3/(K-1)))$ 時間、$O(N+\max_j s_j^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedKaryPileMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4,5},q{15};
    auto a=ordered_kary_pile_merges(p,q,3);
    assert(a && a->cost==21 && a->merges.size()==2);
}
~~~

## 成立する理由

長さ $s$ の区間は最少で $1+(s-1)\bmod(K-1)$ 山に縮む。区間 DP では一山に縮む左区間（長さが $1\bmod(K-1)$）と残りを試す。最終的に一山にできる場合だけ、最後に $K$ 山がそろったところで区間和を一度足す。どの順序解も最後の部分合流をこのように切り分けられる。さらに目標の境界を越す合流は元へ戻せないので、目標群は別々に最適化できる。
