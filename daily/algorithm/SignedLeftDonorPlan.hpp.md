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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedLeftDonorPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedLeftDonorPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/SignedLeftDonorPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedLeftDonorPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct SignedLeftDonation\
    \ {std::size_t from,to;int delta,times;};\n// Inputs must be -1,0,+1. Choose donor\
    \ i<j currently equal to s in {-1,+1},\n// then add s to position j, leaving i\
    \ unchanged.\ninline std::optional<std::vector<SignedLeftDonation>> signed_left_donor_plan(\n\
    \        std::span<const int> p,std::span<const int> q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    const auto n=p.size();std::size_t pos=n,neg=n;\n \
    \   std::vector<SignedLeftDonation> out;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<-1 || p[i]>1 || q[i]<-1 || q[i]>1)return std::nullopt;\n    \
    \    const int d=q[i]-p[i];\n        if(d && (d>0?pos:neg)==n)return std::nullopt;\n\
    \        if(d)out.push_back({d>0?pos:neg,i,d>0?1:-1,d>0?d:-d});\n        if(p[i]==1)pos=i;\n\
    \        if(p[i]==-1)neg=i;\n    }\n    std::reverse(out.begin(),out.end());\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedLeftDonorPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SignedLeftDonorPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\nstruct SignedLeftDonation\
    \ {std::size_t from,to;int delta,times;};\n// Inputs must be -1,0,+1. Choose donor\
    \ i<j currently equal to s in {-1,+1},\n// then add s to position j, leaving i\
    \ unchanged.\ninline std::optional<std::vector<SignedLeftDonation>> signed_left_donor_plan(\n\
    \        std::span<const int> p,std::span<const int> q) {\n    if(p.size()!=q.size())\
    \ return std::nullopt;\n    const auto n=p.size();std::size_t pos=n,neg=n;\n \
    \   std::vector<SignedLeftDonation> out;\n    for(std::size_t i=0;i<n;++i){\n\
    \        if(p[i]<-1 || p[i]>1 || q[i]<-1 || q[i]>1)return std::nullopt;\n    \
    \    const int d=q[i]-p[i];\n        if(d && (d>0?pos:neg)==n)return std::nullopt;\n\
    \        if(d)out.push_back({d>0?pos:neg,i,d>0?1:-1,d>0?d:-d});\n        if(p[i]==1)pos=i;\n\
    \        if(p[i]==-1)neg=i;\n    }\n    std::reverse(out.begin(),out.end());\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SignedLeftDonorPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range_02.cpp
  timestamp: '2026-12-25 01:54:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedLeftDonorPlan.hpp
layout: document
title: "\u5024\xB11\u306E\u5DE6\u8981\u7D20\u3092\u53F3\u5074\u306E\u8981\u7D20\u306B\
  \u52A0\u3048\u308B\u5217\u5909\u63DB"
---

左にある値 +1 または −1 を一つ選び、右側の要素に加えて目標列へ変える。 最短の donor・変更先・符号・反復数。

## API

`eez::daily::signed_left_donor_plan(p,q)`

入力と目標の値は −1,0,1 のみ。donor は変更しない。長さ違い・範囲外・不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SignedLeftDonorPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,1,0}, q{-1,0,1};
    auto a=signed_left_donor_plan(p,q);
    assert(a && a->size()==2 && a->front().from==1);
}
~~~

## 成立する理由

ある位置の左側に元から +1 がなければ、その接頭辞には一度も +1 が出現せず、その位置は増やせない。減少も同様。一方、元から必要符号の donor があれば、右端から直すことで donor の元の値を使い続けられる。各位置の差の絶対値だけ操作するので最短。

**関連問題：** [CF 1333B: Kind Anton](https://codeforces.com/problemset/problem/1333/B)
