---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingTwoListPairSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingTwoListPairSums.hpp
  bundledCode: "#line 2 \"daily/algorithm/ChangingTwoListPairSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingTwoListPairSums.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass ChangingTwoListPairSums{\n    using S=std::int32_t;using\
    \ U=std::uint64_t;std::map<S,U> left_,right_;std::vector<S> b_;\npublic:\n   \
    \ ChangingTwoListPairSums(std::span<const S>a,std::span<const S>b):b_(b.begin(),b.end()){\n\
    \        if(a.size()>std::numeric_limits<std::uint32_t>::max()||b.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag sizes\");\n        for(auto x:a)++left_[x];\n      \
    \  for(auto x:b)++right_[x];}\n    void set(std::size_t i,S x){auto old=b_.at(i);if(old==x)return;auto\
    \ p=right_.find(old);++right_[x];if(--p->second==0)right_.erase(p);b_[i]=x;}\n\
    \    void add(std::size_t i,S d){auto v=std::int64_t(b_.at(i))+d;if(v<std::numeric_limits<S>::min()||v>std::numeric_limits<S>::max())throw\
    \ std::overflow_error(\"updated value\");set(i,static_cast<S>(v));}\n    U count(std::int64_t\
    \ t)const{constexpr std::int64_t lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();if(t<2*lo||t>2*hi)return\
    \ 0;\n        auto a=&left_,b=&right_;if(a->size()>b->size())std::swap(a,b);U\
    \ ans=0;for(auto [x,f]:*a){auto y=t-x;if(y<lo||y>hi)continue;auto it=b->find(S(y));if(it!=b->end())ans+=f*it->second;}return\
    \ ans;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingTwoListPairSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingTwoListPairSums.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass ChangingTwoListPairSums{\n    using S=std::int32_t;using\
    \ U=std::uint64_t;std::map<S,U> left_,right_;std::vector<S> b_;\npublic:\n   \
    \ ChangingTwoListPairSums(std::span<const S>a,std::span<const S>b):b_(b.begin(),b.end()){\n\
    \        if(a.size()>std::numeric_limits<std::uint32_t>::max()||b.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag sizes\");\n        for(auto x:a)++left_[x];\n      \
    \  for(auto x:b)++right_[x];}\n    void set(std::size_t i,S x){auto old=b_.at(i);if(old==x)return;auto\
    \ p=right_.find(old);++right_[x];if(--p->second==0)right_.erase(p);b_[i]=x;}\n\
    \    void add(std::size_t i,S d){auto v=std::int64_t(b_.at(i))+d;if(v<std::numeric_limits<S>::min()||v>std::numeric_limits<S>::max())throw\
    \ std::overflow_error(\"updated value\");set(i,static_cast<S>(v));}\n    U count(std::int64_t\
    \ t)const{constexpr std::int64_t lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();if(t<2*lo||t>2*hi)return\
    \ 0;\n        auto a=&left_,b=&right_;if(a->size()>b->size())std::swap(a,b);U\
    \ ans=0;for(auto [x,f]:*a){auto y=t-x;if(y<lo||y>hi)continue;auto it=b->find(S(y));if(it!=b->end())ans+=f*it->second;}return\
    \ ans;}\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChangingTwoListPairSums.hpp
  requiredBy:
  - tests/multiset_expansion_15.cpp
  - tests/multiset_expansion_15_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChangingTwoListPairSums.hpp
layout: document
title: "\u7247\u65B9\u306E\u888B\u306E\u5024\u3092\u66F4\u65B0\u3057\u3001\u4E8C\u888B\
  \u304B\u3089\u4E00\u54C1\u305A\u3064\u9078\u3093\u3060\u548C\u304C\u6307\u5B9A\u5024\
  \u306B\u306A\u308B\u5BFE\u6570\u3092\u7B54\u3048\u308B"
---

第1列は固定し、第2列では添字を指定して値を変更する。各照会では別々の列から一品ずつ取り和を $T$ にする。 現在の入力に対し条件を満たす添字対の総数を返す。

## API

`ChangingTwoListPairSums(first,second)`、`set(i,x),add(i,delta),count(target)`。値は符号付き32ビット、各列長は32ビット以下。

~~~cpp
#include "daily/algorithm/ChangingTwoListPairSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,1},b{2,3}; ChangingTwoListPairSums m(a,b); assert(m.count(3)==2); m.add(0,1); assert(m.count(4)==4);
}
~~~

## 正当性と計算量

各袋の値ごとの重複数を保持する。片側を変更すると古い値と新しい値の二つの度数だけが変わる。照会では小さい種類数の袋の値 $x$ ごとに、反対の袋の $T-x$ の度数との積を加える。

異なる値の数を $A,B$ として更新 $O(\log(B+2))$、照会 $O(\min(A,B)\log(\max(A,B)+2))$、空間 $O(A+B+N_2)$。
