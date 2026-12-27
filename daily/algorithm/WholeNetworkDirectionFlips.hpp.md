---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WholeNetworkDirectionFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholeNetworkDirectionFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/WholeNetworkDirectionFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WholeNetworkDirectionFlips.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WholeNetworkDirectionFlips.hpp\"\
    \n#include <array>\n#include <functional>\n#include <optional>\n#include <queue>\n\
    #include <tuple>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ whole_network_direction_flips(int n,const std::vector<std::pair<int,int>>& edges,int\
    \ s,int t,std::uint32_t flip_cost){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);\n\
    \    std::vector<std::array<std::vector<int>,2>>g(n);for(auto [u,v]:edges){check(u>=0&&u<n&&v>=0&&v<n);g[u][0].push_back(v);g[v][1].push_back(u);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>d(n,{hi,hi});using\
    \ S=std::tuple<U,int,int>;\n    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);\n\
    \    auto relax=[&](int v,int p,U x){if(x<d[v][p]){d[v][p]=x;q.emplace(x,v,p);}};\n\
    \    while(!q.empty()){auto [x,v,p]=q.top();q.pop();if(x!=d[v][p])continue;if(v==t)return\
    \ x;\n        relax(v,p^1,x+flip_cost);for(int w:g[v][p])relax(w,p,x+1);}\n  \
    \  return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholeNetworkDirectionFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WholeNetworkDirectionFlips.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <functional>\n\
    #include <optional>\n#include <queue>\n#include <tuple>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::optional<std::uint64_t> whole_network_direction_flips(int\
    \ n,const std::vector<std::pair<int,int>>& edges,int s,int t,std::uint32_t flip_cost){\n\
    \    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);\n    std::vector<std::array<std::vector<int>,2>>g(n);for(auto\
    \ [u,v]:edges){check(u>=0&&u<n&&v>=0&&v<n);g[u][0].push_back(v);g[v][1].push_back(u);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>d(n,{hi,hi});using\
    \ S=std::tuple<U,int,int>;\n    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);\n\
    \    auto relax=[&](int v,int p,U x){if(x<d[v][p]){d[v][p]=x;q.emplace(x,v,p);}};\n\
    \    while(!q.empty()){auto [x,v,p]=q.top();q.pop();if(x!=d[v][p])continue;if(v==t)return\
    \ x;\n        relax(v,p^1,x+flip_cost);for(int w:g[v][p])relax(w,p,x+1);}\n  \
    \  return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WholeNetworkDirectionFlips.hpp
  requiredBy:
  - tests/sequence_transport/batch2_09.cpp
  - tests/sequence_transport/official2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WholeNetworkDirectionFlips.hpp
layout: document
title: "\u9053\u8DEF\u5168\u4F53\u306E\u5411\u304D\u3092\u4E00\u62EC\u53CD\u8EE2\u3057\
  \u306A\u304C\u3089\u6700\u5C11\u8CBB\u7528\u3067\u79FB\u52D5\u3059\u308B"
---

## 問題

有向道路の順行に1、道路すべての向きの同時反転にXを払う。始点から終点へ到達する最少費用。

## API

`whole_network_direction_flips(n, edges, s, t, flip_cost)`。頂点番号は 0 始まり。反転料金は非負の `uint32_t`。最小費用を `optional<uint64_t>` で返す。

## 計算量

$N$ 頂点、$M$ 辺に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

反転回数の偶奇だけで全道路の状態が決まる。都市と偶奇の直積で、同じ都市の層間を反転料金、層内を向きに従って 1 で結ぶと、元の旅程と費用を保った対応がある。全辺非負なので Dijkstra 法でよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WholeNetworkDirectionFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(whole_network_direction_flips(3,{{1,0},{1,2}},0,2,3)==8);
}
~~~
{% endraw %}
