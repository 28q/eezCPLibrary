---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
  bundledCode: "#line 2 \"daily/algorithm/AcyclicCompletionOfRoadDirections.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AcyclicCompletionOfRoadDirections.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct AcyclicCompletionOfRoadDirections\
    \ {\n    struct Road{int from,to;bool fixed;};\n    static std::optional<std::vector<std::pair<int,int>>>\
    \ orient(int n,const std::vector<Road>& roads) {\n        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);\n\
    \        bool loop=false;for(auto [u,v,fixed]:roads){check(u>=0&&u<n&&v>=0&&v<n);loop|=u==v;if(fixed){g[u].push_back(v);++deg[v];}}\n\
    \        if(loop)return std::nullopt;\n        std::vector<int>q,pos(n);for(int\
    \ u=0;u<n;++u)if(!deg[u])q.push_back(u);\n        for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];pos[u]=static_cast<int>(i);for(int v:g[u])if(!--deg[v])q.push_back(v);}\n\
    \        if(size(q.size())!=n)return std::nullopt;\n        std::vector<std::pair<int,int>>out;for(auto\
    \ [u,v,fixed]:roads){if(!fixed&&pos[u]>pos[v])std::swap(u,v);out.emplace_back(u,v);}return\
    \ out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicCompletionOfRoadDirections.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct AcyclicCompletionOfRoadDirections {\n    struct\
    \ Road{int from,to;bool fixed;};\n    static std::optional<std::vector<std::pair<int,int>>>\
    \ orient(int n,const std::vector<Road>& roads) {\n        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);\n\
    \        bool loop=false;for(auto [u,v,fixed]:roads){check(u>=0&&u<n&&v>=0&&v<n);loop|=u==v;if(fixed){g[u].push_back(v);++deg[v];}}\n\
    \        if(loop)return std::nullopt;\n        std::vector<int>q,pos(n);for(int\
    \ u=0;u<n;++u)if(!deg[u])q.push_back(u);\n        for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];pos[u]=static_cast<int>(i);for(int v:g[u])if(!--deg[v])q.push_back(v);}\n\
    \        if(size(q.size())!=n)return std::nullopt;\n        std::vector<std::pair<int,int>>out;for(auto\
    \ [u,v,fixed]:roads){if(!fixed&&pos[u]>pos[v])std::swap(u,v);out.emplace_back(u,v);}return\
    \ out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
  requiredBy:
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AcyclicCompletionOfRoadDirections.hpp
layout: document
title: "\u5411\u304D\u304C\u672A\u5B9A\u306E\u9053\u8DEF\u3092\u6709\u5411\u9589\u8DEF\
  \u306A\u3057\u306B\u5272\u308A\u5F53\u3066\u308B"
---

## 問題

方向が固定された道路と未定の道路を含む網が与えられる。固定済みの向きを保ち、すべてを向き付けて閉路を避けられるか判定し、一例を返す。

## API

`AcyclicCompletionOfRoadDirections::orient(n,roads)` は `optional<vector<pair<int,int>>>` を返す。`Road{from,to,fixed}` は固定または未定の道路。並列道路も許す。自己ループは向きと無関係に不可能。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

固定道路自体が閉路を含めば解は存在しない。そうでなければそのトポロジカル順に未定道路を前から後ろへ向けることで、固定道路も含めすべての辺が同じ順序を進むため、閉路を作らない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AcyclicCompletionOfRoadDirections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=AcyclicCompletionOfRoadDirections;
    std::vector<A::Road> e{{0,1,true},{1,2,true},{2,0,false}};
    auto z=A::orient(3,e);
    assert(z && (*z)[2]==std::make_pair(0,2));
}
~~~
{% endraw %}
