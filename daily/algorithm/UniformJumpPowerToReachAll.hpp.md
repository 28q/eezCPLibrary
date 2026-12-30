---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformJumpPowerToReachAll.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformJumpPowerToReachAll.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformJumpPowerToReachAll.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformJumpPowerToReachAll.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformJumpPowerToReachAll.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct JumpPlatform{std::int32_t\
    \ x,y;std::uint32_t power;};\ninline std::pair<std::uint64_t,int> uniform_jump_power_to_reach_all(const\
    \ std::vector<JumpPlatform>& a){\n    using namespace transport_detail;int n=size(a.size());check(n>0);std::vector<std::vector<U>>\
    \ need(n,std::vector<U>(n));U high=0;\n    auto diff=[](std::int32_t a0,std::int32_t\
    \ b0)->U{std::int64_t x=std::int64_t(a0)-b0;return U(x<0?-x:x);};\n    for(int\
    \ i=0;i<n;++i){check(a[i].power>0);for(int j=0;j<n;++j){U d=diff(a[i].x,a[j].x)+diff(a[i].y,a[j].y);\n\
    \        need[i][j]=d/a[i].power+U(d%a[i].power!=0);high=std::max(high,need[i][j]);}}\n\
    \    auto start=[&](U cap){std::vector<char> seen(n);\n        auto visit=[&](int\
    \ r){std::vector<int> q{r};seen[r]=1;for(std::size_t j=0;j<q.size();++j)for(int\
    \ v=0;v<n;++v)\n                    if(!seen[v] && need[q[j]][v]<=cap){seen[v]=1;q.push_back(v);}\n\
    \            return size(q.size());};\n        int root=0;for(int r=0;r<n;++r)if(!seen[r]){visit(r);root=r;}\n\
    \        std::fill(seen.begin(),seen.end(),0);return visit(root)==n?root:-1;\n\
    \    };\n    U lo=0;while(lo<high){U mid=lo+(high-lo)/2;if(start(mid)>=0)high=mid;else\
    \ lo=mid+1;}\n    return {lo,start(lo)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformJumpPowerToReachAll.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformJumpPowerToReachAll.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct JumpPlatform{std::int32_t x,y;std::uint32_t power;};\ninline std::pair<std::uint64_t,int>\
    \ uniform_jump_power_to_reach_all(const std::vector<JumpPlatform>& a){\n    using\
    \ namespace transport_detail;int n=size(a.size());check(n>0);std::vector<std::vector<U>>\
    \ need(n,std::vector<U>(n));U high=0;\n    auto diff=[](std::int32_t a0,std::int32_t\
    \ b0)->U{std::int64_t x=std::int64_t(a0)-b0;return U(x<0?-x:x);};\n    for(int\
    \ i=0;i<n;++i){check(a[i].power>0);for(int j=0;j<n;++j){U d=diff(a[i].x,a[j].x)+diff(a[i].y,a[j].y);\n\
    \        need[i][j]=d/a[i].power+U(d%a[i].power!=0);high=std::max(high,need[i][j]);}}\n\
    \    auto start=[&](U cap){std::vector<char> seen(n);\n        auto visit=[&](int\
    \ r){std::vector<int> q{r};seen[r]=1;for(std::size_t j=0;j<q.size();++j)for(int\
    \ v=0;v<n;++v)\n                    if(!seen[v] && need[q[j]][v]<=cap){seen[v]=1;q.push_back(v);}\n\
    \            return size(q.size());};\n        int root=0;for(int r=0;r<n;++r)if(!seen[r]){visit(r);root=r;}\n\
    \        std::fill(seen.begin(),seen.end(),0);return visit(root)==n?root:-1;\n\
    \    };\n    U lo=0;while(lo<high){U mid=lo+(high-lo)/2;if(start(mid)>=0)high=mid;else\
    \ lo=mid+1;}\n    return {lo,start(lo)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformJumpPowerToReachAll.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformJumpPowerToReachAll.hpp
layout: document
title: "\u5EA7\u6A19\u3068\u9802\u70B9\u5225\u79FB\u52D5\u529B\u306B\u5171\u901A\u500D\
  \u7387\u3092\u639B\u3051\u308B\u5168\u70B9\u5230\u9054\u306E\u6700\u5C0F\u500D\u7387"
---

## 問題

座標と跳躍力を持つ地点に対し、跳躍力を共通倍率で強化する。どこか一点から全地点へ渡れる最小非負整数倍率と始点を求める。

## API

`uniform_jump_power_to_reach_all(points)`。各 `JumpPlatform{x,y,power}` は符号付き 32 ビット座標と正の `uint32_t` の力。1 地点以上。

## 計算量

最大の一跳び必要倍率を $W$ として時間 $O(N^2\log(W+2))$、空間 $O(N^2)$。

## なぜ正しいか

各方向の直接移動に必要な倍率を整数切り上げで用意する。倍率を固定すると全域到達できる始点があるかの問題。全点 DFS の最後の探索根以外は、後から探索された根に届かないから候補から外れる。候補から再探索して確定し、単調性により倍率を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformJumpPowerToReachAll.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=uniform_jump_power_to_reach_all({{0,0,1},{6,0,3}});
    assert(z.first==2 && z.second==1);
}
~~~
{% endraw %}
