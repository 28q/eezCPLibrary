---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_chain_and_anchored_plans.cpp
    title: tests/daily_chain_and_anchored_plans.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/KDisjointSubarrayPlan.hpp
  bundledCode: "#line 2 \"daily/dp/KDisjointSubarrayPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct DisjointSubarrayPlan\
    \ {\n    std::int64_t score;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ intervals;\n};\n\ninline std::optional<DisjointSubarrayPlan> k_disjoint_subarray_plan(\n\
    \    std::span<const std::int64_t> a,std::size_t count,std::size_t min_length=1,\n\
    \    std::size_t max_length=std::numeric_limits<std::size_t>::max(),std::size_t\
    \ gap=0) {\n    using I=std::int64_t;\n    const auto n=a.size();\n    if(!min_length\
    \ || min_length>max_length)throw std::invalid_argument(\"invalid subarray lengths\"\
    );\n    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"disjoint subarray size\");\n    if(!count)return DisjointSubarrayPlan{0,{}};\n\
    \    if(count>n/min_length || (count>1 && gap>(n-count*min_length)/(count-1)))\n\
    \        return std::nullopt;\n    std::vector<I> sum(n+1);\n    for(std::size_t\
    \ i=0;i<n;++i){\n        if(a[i]<-1'000'000'000 || a[i]>1'000'000'000)throw std::out_of_range(\"\
    disjoint subarray value\");\n        sum[i+1]=sum[i]+a[i];\n    }\n    const auto\
    \ before=[&](std::size_t left){return left>gap?left-gap:0;};\n    std::vector<std::optional<I>>\
    \ old(n+1,I{0}),next(n+1);\n    std::vector<std::vector<std::size_t>> take(count,std::vector<std::size_t>(n+1,n));\n\
    \    for(std::size_t t=0;t<count;++t){\n        std::deque<std::pair<std::size_t,I>>\
    \ q;\n        next[0]=std::nullopt;\n        for(std::size_t r=1;r<=n;++r){\n\
    \            next[r]=next[r-1];\n            if(r<min_length)continue;\n     \
    \       const auto l=r-min_length,lo=r>max_length?r-max_length:0;\n          \
    \  if(const auto base=old[before(l)]){\n                const auto x=*base-sum[l];\n\
    \                while(!q.empty()&&q.back().second<x)q.pop_back();\n         \
    \       q.emplace_back(l,x);\n            }\n            while(!q.empty()&&q.front().first<lo)q.pop_front();\n\
    \            if(!q.empty()){\n                const auto [j,x]=q.front();\n  \
    \              const auto value=x+sum[r];\n                if(!next[r]||value>*next[r]){\n\
    \                    next[r]=value;take[t][r]=j;\n                }\n        \
    \    }\n        }\n        old.swap(next);\n    }\n    if(!old[n])return std::nullopt;\n\
    \    DisjointSubarrayPlan out{*old[n],{}};\n    for(auto t=count,r=n;t--;){\n\
    \        while(take[t][r]==n)--r;\n        const auto l=take[t][r];\n        out.intervals.emplace_back(l,r);r=before(l);\n\
    \    }\n    std::reverse(out.intervals.begin(),out.intervals.end());\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/KDisjointSubarrayPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/KDisjointSubarrayPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct DisjointSubarrayPlan\
    \ {\n    std::int64_t score;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ intervals;\n};\n\ninline std::optional<DisjointSubarrayPlan> k_disjoint_subarray_plan(\n\
    \    std::span<const std::int64_t> a,std::size_t count,std::size_t min_length=1,\n\
    \    std::size_t max_length=std::numeric_limits<std::size_t>::max(),std::size_t\
    \ gap=0) {\n    using I=std::int64_t;\n    const auto n=a.size();\n    if(!min_length\
    \ || min_length>max_length)throw std::invalid_argument(\"invalid subarray lengths\"\
    );\n    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n        throw\
    \ std::length_error(\"disjoint subarray size\");\n    if(!count)return DisjointSubarrayPlan{0,{}};\n\
    \    if(count>n/min_length || (count>1 && gap>(n-count*min_length)/(count-1)))\n\
    \        return std::nullopt;\n    std::vector<I> sum(n+1);\n    for(std::size_t\
    \ i=0;i<n;++i){\n        if(a[i]<-1'000'000'000 || a[i]>1'000'000'000)throw std::out_of_range(\"\
    disjoint subarray value\");\n        sum[i+1]=sum[i]+a[i];\n    }\n    const auto\
    \ before=[&](std::size_t left){return left>gap?left-gap:0;};\n    std::vector<std::optional<I>>\
    \ old(n+1,I{0}),next(n+1);\n    std::vector<std::vector<std::size_t>> take(count,std::vector<std::size_t>(n+1,n));\n\
    \    for(std::size_t t=0;t<count;++t){\n        std::deque<std::pair<std::size_t,I>>\
    \ q;\n        next[0]=std::nullopt;\n        for(std::size_t r=1;r<=n;++r){\n\
    \            next[r]=next[r-1];\n            if(r<min_length)continue;\n     \
    \       const auto l=r-min_length,lo=r>max_length?r-max_length:0;\n          \
    \  if(const auto base=old[before(l)]){\n                const auto x=*base-sum[l];\n\
    \                while(!q.empty()&&q.back().second<x)q.pop_back();\n         \
    \       q.emplace_back(l,x);\n            }\n            while(!q.empty()&&q.front().first<lo)q.pop_front();\n\
    \            if(!q.empty()){\n                const auto [j,x]=q.front();\n  \
    \              const auto value=x+sum[r];\n                if(!next[r]||value>*next[r]){\n\
    \                    next[r]=value;take[t][r]=j;\n                }\n        \
    \    }\n        }\n        old.swap(next);\n    }\n    if(!old[n])return std::nullopt;\n\
    \    DisjointSubarrayPlan out{*old[n],{}};\n    for(auto t=count,r=n;t--;){\n\
    \        while(take[t][r]==n)--r;\n        const auto l=take[t][r];\n        out.intervals.emplace_back(l,r);r=before(l);\n\
    \    }\n    std::reverse(out.intervals.begin(),out.intervals.end());\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/KDisjointSubarrayPlan.hpp
  requiredBy:
  - tests/daily_chain_and_anchored_plans.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/KDisjointSubarrayPlan.hpp
layout: document
title: "\u9577\u3055\u3068\u9593\u9694\u306E\u5236\u7D04\u4ED8\u304DK\u500B\u306E\u90E8\
  \u5206\u914D\u5217\u306E\u6700\u5927\u548C"
---

符号付き整数列と区間数に対して、互いに重ならない非空区間をちょうど指定数だけ選び、選択要素の和を最大にする。各区間の長さと区間同士の距離を制限できる。

## API

- `k_disjoint_subarray_plan(a,count,min_length=1,max_length=SIZE_MAX,gap=0)`： `score` が最大和、`intervals` が位置順の0始まりの半開区間列。ちょうど指定数を選ぶので、最大和が負になることもある。
- 連続する区間の間に少なくとも `gap` 個の未選択要素を置く。列の両端に余白は不要。区間数 $0$ なら空の選択、実現不能なら `nullopt`。

## 制約（適用条件）

- $N\leq2^{31}-1$、要素の絶対値 $10^9$ 以下。最小長は正、最大長は最小長以上。違反は長さ指定なら `std::invalid_argument`、列長なら `std::length_error`。
  実際に最適化へ進む場合、要素が範囲外なら `std::out_of_range`。個数0や長さ・間隔だけで不可能と分かる場合は要素を検査しない。
- 区間数を1つ増やすとき、可能な左端の最大値を単調キューで維持する。列長 $N$ と区間数 $K$ に対し時間 $O(KN)$、復元込みの空間 $O(KN)$（$K\geq1$）。

検索例：長さ制限付きでK区間を抜き出す、部分配列和を足して最大化、exact K disjoint maximum subarrays with gaps.
