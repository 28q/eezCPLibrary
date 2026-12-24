---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostMinSumContractions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostMinSumContractions.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeftmostMinSumContractions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostMinSumContractions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <vector>\n\nnamespace eez::daily {\nstruct MinSumContraction\
    \ {std::size_t left,split,right;std::int64_t value;};\n// Repeatedly merge the\
    \ adjacent pair with least sum, ties going to the leftmost.\n// Stop at the requested\
    \ length; test exact equality, not merely sortedness.\ninline std::optional<std::vector<MinSumContraction>>\
    \ leftmost_min_sum_contractions(\n        std::span<const int> p,std::span<const\
    \ std::int64_t> q){\n    const auto n=p.size();if(q.size()>n || (!q.size() &&\
    \ n))return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::int64_t> val(p.begin(),p.end());std::vector<std::size_t>\
    \ prev(n),next(n),generation(n);\n    using Item=std::tuple<std::int64_t,std::size_t,std::size_t,std::size_t,std::size_t>;\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> heap;\n  \
    \  auto offer=[&](std::size_t l){if(l<n && next[l]<n){auto r=next[l];heap.emplace(val[l]+val[r],l,r,generation[l],generation[r]);}};\n\
    \    for(std::size_t i=0;i<n;++i){prev[i]=i?i-1:n;next[i]=i+1;}\n    for(std::size_t\
    \ i=0;i<n;++i)offer(i);\n    std::vector<MinSumContraction> ans;\n    while(ans.size()<n-q.size()){\n\
    \        auto [sum,l,r,a,b]=heap.top();heap.pop();\n        if(generation[l]!=a\
    \ || generation[r]!=b || next[l]!=r)continue;\n        ans.push_back({l,r,next[r],sum});++generation[l];++generation[r];\n\
    \        val[l]=sum;next[l]=next[r];if(next[l]!=n)prev[next[l]]=l;\n        offer(prev[l]);offer(l);\n\
    \    }\n    auto i=std::size_t(0);for(auto x:q){if(i==n || val[i]!=x)return std::nullopt;i=next[i];}\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostMinSumContractions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostMinSumContractions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <vector>\n\nnamespace eez::daily {\nstruct MinSumContraction\
    \ {std::size_t left,split,right;std::int64_t value;};\n// Repeatedly merge the\
    \ adjacent pair with least sum, ties going to the leftmost.\n// Stop at the requested\
    \ length; test exact equality, not merely sortedness.\ninline std::optional<std::vector<MinSumContraction>>\
    \ leftmost_min_sum_contractions(\n        std::span<const int> p,std::span<const\
    \ std::int64_t> q){\n    const auto n=p.size();if(q.size()>n || (!q.size() &&\
    \ n))return std::nullopt;\n    if(n>std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    std::vector<std::int64_t> val(p.begin(),p.end());std::vector<std::size_t>\
    \ prev(n),next(n),generation(n);\n    using Item=std::tuple<std::int64_t,std::size_t,std::size_t,std::size_t,std::size_t>;\n\
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> heap;\n  \
    \  auto offer=[&](std::size_t l){if(l<n && next[l]<n){auto r=next[l];heap.emplace(val[l]+val[r],l,r,generation[l],generation[r]);}};\n\
    \    for(std::size_t i=0;i<n;++i){prev[i]=i?i-1:n;next[i]=i+1;}\n    for(std::size_t\
    \ i=0;i<n;++i)offer(i);\n    std::vector<MinSumContraction> ans;\n    while(ans.size()<n-q.size()){\n\
    \        auto [sum,l,r,a,b]=heap.top();heap.pop();\n        if(generation[l]!=a\
    \ || generation[r]!=b || next[l]!=r)continue;\n        ans.push_back({l,r,next[r],sum});++generation[l];++generation[r];\n\
    \        val[l]=sum;next[l]=next[r];if(next[l]!=n)prev[next[l]]=l;\n        offer(prev[l]);offer(l);\n\
    \    }\n    auto i=std::size_t(0);for(auto x:q){if(i==n || val[i]!=x)return std::nullopt;i=next[i];}\n\
    \    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftmostMinSumContractions.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftmostMinSumContractions.hpp
layout: document
title: "\u6700\u5C0F\u548C\u306E\u96A3\u63A5\u5BFE\u3092\u5DE6\u512A\u5148\u3067\u7E2E\
  \u7D04\u3059\u308B"
---

和が最小の隣接二要素を一個の和に縮める。同点なら最左の対を選び、指定した列を経由するかを判定する。 唯一の縮約列。各手を元の隣接区間で記録。

## API

`eez::daily::leftmost_min_sum_contractions(p,q)`

P は int、Q は int64_t の列。負数可、空でない列を長さ 0 にはできない。目標長に達した時に完全一致しなければ `std::nullopt`。N≤INT_MAX。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LeftmostMinSumContractions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,1,3};
    std::vector<std::int64_t> q{5,3};
    auto a=leftmost_min_sum_contractions(p,q);
    assert(a && a->size()==2 && a->front().left==1);
}
~~~

## 成立する理由

各生存区間を元の左端で識別し、隣接関係を双方向リストで持つ。候補を (和,元左端) 順のヒープに置くと同点規則も一致する。合体の両端の世代番号と隣接関係を確認して古い候補を捨て、更新された高々二辺だけを再登録する。
