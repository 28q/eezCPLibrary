---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonshorteningRoadAdditions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonshorteningRoadAdditions.hpp
  bundledCode: "#line 2 \"daily/algorithm/NonshorteningRoadAdditions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonshorteningRoadAdditions.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NonshorteningRoadAdditions.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct NonshorteningRoadAdditions\
    \ {\n    static std::uint64_t count(int n,std::span<const std::pair<int,int>>\
    \ edges,int s,int t) {\n        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n);\n\
    \        std::vector<std::vector<int>> g(n);for(auto [u,v]:edges){\n         \
    \   check(0<=u&&u<n&&0<=v&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto bfs=[&](int x){std::vector<int>d(n,-1),q{x};d[x]=0;\n          \
    \  for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \            check(size(q.size())==n);return d;};\n        auto a=bfs(s),b=bfs(t);std::vector<int>\
    \ tag(n,-1);U ans=0;\n        for(int u=0;u<n;++u){for(int v:g[u]){check(tag[v]!=u);tag[v]=u;}\n\
    \            for(int v=u+1;v<n;++v)if(tag[v]!=u&&1LL+a[u]+b[v]>=a[t]&&1LL+a[v]+b[u]>=a[t])++ans;\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonshorteningRoadAdditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonshorteningRoadAdditions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct NonshorteningRoadAdditions {\n    static std::uint64_t count(int n,std::span<const\
    \ std::pair<int,int>> edges,int s,int t) {\n        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n);\n\
    \        std::vector<std::vector<int>> g(n);for(auto [u,v]:edges){\n         \
    \   check(0<=u&&u<n&&0<=v&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto bfs=[&](int x){std::vector<int>d(n,-1),q{x};d[x]=0;\n          \
    \  for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \            check(size(q.size())==n);return d;};\n        auto a=bfs(s),b=bfs(t);std::vector<int>\
    \ tag(n,-1);U ans=0;\n        for(int u=0;u<n;++u){for(int v:g[u]){check(tag[v]!=u);tag[v]=u;}\n\
    \            for(int v=u+1;v<n;++v)if(tag[v]!=u&&1LL+a[u]+b[v]>=a[t]&&1LL+a[v]+b[u]>=a[t])++ans;\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NonshorteningRoadAdditions.hpp
  requiredBy:
  - tests/sequence_transport/batch2_26.cpp
  - tests/sequence_transport/official2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonshorteningRoadAdditions.hpp
layout: document
title: "\u4E8C\u99C5\u9593\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u7E2E\u3081\u306A\u3044\
  \u8FFD\u52A0\u9053\u8DEF\u306E\u5019\u88DC\u6570"
---

## 問題

単純連結無向道路網に存在しない道路を一本追加する。指定された二駅の最短距離が元より短くならない追加の仕方を数える。

## API

`NonshorteningRoadAdditions::count(n, roads, s, t)`。0 始まりの単純連結無向グラフ。既存辺、自己ループは追加候補にしない。入力違反は例外。

## 計算量

時間 $O(N^2+M)$、空間 $O(N+M)$。

## なぜ正しいか

最短路が新辺を使うなら、向きは二通りで高々一度だけ通る。両方向の候補 $d_s(u)+1+d_t(v)$、$d_s(v)+1+d_t(u)$ が元の距離以上なら安全。起点ごとに隣を印して既存辺を除く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NonshorteningRoadAdditions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> r{{0,1},{1,2},{2,3}};
    assert(NonshorteningRoadAdditions::count(4,r,0,3)==0);
}
~~~
{% endraw %}
