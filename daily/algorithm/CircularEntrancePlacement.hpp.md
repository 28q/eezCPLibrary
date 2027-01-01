---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularEntrancePlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularEntrancePlacement.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularEntrancePlacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularEntrancePlacement.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CircularEntrancePlacement.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\ninline std::uint64_t circular_entrance_distance(std::span<const\
    \ std::uint32_t>a,int k){\n    using namespace transport_detail;int n=size(a.size());if(!n){check(k==0);return\
    \ 0;}check(k>=1&&k<=n);if(k==n)return 0;\n    constexpr U hi=std::numeric_limits<U>::max();std::optional<U>best;\n\
    \    for(int first=0;first<n;++first){std::vector<std::optional<U>> dp(std::size_t(n)+1),next(dp.size());dp[0]=0;\n\
    \        for(int h=0;h<k;++h){std::fill(next.begin(),next.end(),std::nullopt);\n\
    \            for(int begin=h;begin<n;++begin)if(dp[begin]){U cost=0;for(int j=begin;j<n;++j){\n\
    \                U addend=U(j-begin)*a[(std::size_t(first)+j)%n];if(cost>hi-addend)break;cost+=addend;\n\
    \                if(*dp[begin]>hi-cost)break;\n                U x=*dp[begin]+cost;auto&\
    \ v=next[j+1];if(!v||x<*v)v=x;}}\n            dp.swap(next);}\n        if(dp.back()&&(!best||*dp.back()<*best))best=dp.back();}\n\
    \    if(!best)throw std::overflow_error(\"circular entrance total distance\");\n\
    \    return *best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularEntrancePlacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularEntrancePlacement.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t circular_entrance_distance(std::span<const std::uint32_t>a,int\
    \ k){\n    using namespace transport_detail;int n=size(a.size());if(!n){check(k==0);return\
    \ 0;}check(k>=1&&k<=n);if(k==n)return 0;\n    constexpr U hi=std::numeric_limits<U>::max();std::optional<U>best;\n\
    \    for(int first=0;first<n;++first){std::vector<std::optional<U>> dp(std::size_t(n)+1),next(dp.size());dp[0]=0;\n\
    \        for(int h=0;h<k;++h){std::fill(next.begin(),next.end(),std::nullopt);\n\
    \            for(int begin=h;begin<n;++begin)if(dp[begin]){U cost=0;for(int j=begin;j<n;++j){\n\
    \                U addend=U(j-begin)*a[(std::size_t(first)+j)%n];if(cost>hi-addend)break;cost+=addend;\n\
    \                if(*dp[begin]>hi-cost)break;\n                U x=*dp[begin]+cost;auto&\
    \ v=next[j+1];if(!v||x<*v)v=x;}}\n            dp.swap(next);}\n        if(dp.back()&&(!best||*dp.back()<*best))best=dp.back();}\n\
    \    if(!best)throw std::overflow_error(\"circular entrance total distance\");\n\
    \    return *best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularEntrancePlacement.hpp
  requiredBy:
  - tests/sequence_transport/official2_07.cpp
  - tests/sequence_transport/batch2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularEntrancePlacement.hpp
layout: document
title: "\u5186\u5468\u4E0A\u306E K \u59CB\u70B9\u304B\u3089\u4E00\u65B9\u5411\u3078\
  \u306E\u91CD\u307F\u4ED8\u304D\u8DDD\u96E2\u548C\u6700\u5C0F\u5316"
---

## 問題

円周の各部屋に来る人数があり、ちょうどK個の扉を設置する。各客が一方向に歩行して自室に至る総距離を最小化。

## API

`circular_entrance_distance(demand,k)` はちょうど $k$ 個の入口を置き、番号が増す向きに各人を自室まで歩かせる最少距離。需要は `uint32_t`。空円なら `k=0` のみ。他は $1\le k\le N$。範囲外の値が必要なら `overflow_error`。

## 計算量

時間 $O(KN^3)$、補助空間 $O(N)$。$N$ が 100 程度の小規模円環向け。

## なぜ正しいか

最適配置に含まれる入口の一つを円の先頭に固定すると、各入口は次の入口の直前までの連続区間を受け持つ。区間の先頭から各需要までの距離を集計しながら、入口数と処理済み区間長で分割 DP する。全切断位置を試せば最適配置を含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularEntrancePlacement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,0,2,0};assert(circular_entrance_distance(a,2)==0);
}
~~~
{% endraw %}
