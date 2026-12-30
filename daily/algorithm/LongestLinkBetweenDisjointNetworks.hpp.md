---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct LongestNetworkLink{int\
    \ length,left,right;};\ninline LongestNetworkLink longest_link_between_disjoint_networks(int\
    \ n,const std::vector<std::pair<int,int>>& edges,int s,int t){\n    using namespace\
    \ transport_detail;check(n>0 && s>=0 && s<n && t>=0 && t<n && s!=t);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto[a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> depth(n,-1);auto far=[&](int start){std::vector<int> q{start};depth[start]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(depth[u]<0){depth[u]=depth[q[i]]+1;q.push_back(u);}return\
    \ q.back();};\n    int x=far(s);check(depth[t]<0);int y=far(t);check(std::find(depth.begin(),depth.end(),-1)==depth.end());return\
    \ {depth[x]+depth[y]+1,x,y};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct LongestNetworkLink{int length,left,right;};\ninline LongestNetworkLink\
    \ longest_link_between_disjoint_networks(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int s,int t){\n    using namespace transport_detail;check(n>0 && s>=0\
    \ && s<n && t>=0 && t<n && s!=t);std::vector<std::vector<int>> g(n);\n    for(auto[a,b]:edges){check(a>=0\
    \ && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n    std::vector<int>\
    \ depth(n,-1);auto far=[&](int start){std::vector<int> q{start};depth[start]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int u:g[q[i]])if(depth[u]<0){depth[u]=depth[q[i]]+1;q.push_back(u);}return\
    \ q.back();};\n    int x=far(s);check(depth[t]<0);int y=far(t);check(std::find(depth.begin(),depth.end(),-1)==depth.end());return\
    \ {depth[x]+depth[y]+1,x,y};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
layout: document
title: "\u4E8C\u9023\u7D50\u6210\u5206\u3092\u4E00\u8FBA\u3067\u63A5\u7D9A\u3059\u308B\
  \u6307\u5B9A\u9802\u70B9\u5BFE\u8DDD\u96E2\u306E\u6700\u5927\u5316"
---

## 問題

互いに分かれた二つの連結無向道路網と各側の指定駅に対し、片側ずつ一駅を選んで道路を一本追加する。指定二駅の最短距離を最大にする接続を求める。

## API

`longest_link_between_disjoint_networks(n,edges,s,t)`。頂点全体は二つの連結成分で、$s,t$ が異なる側に属すること。駅番号は 0 始まり。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

どの始終点間の道も追加辺を越えるので、最短距離は両側の指定駅から接続先までの距離の和 + 1。二側の接続先は独立なので、それぞれの指定駅から最も遠い駅を幅優先探索で選べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=longest_link_between_disjoint_networks(4,{{0,1},{2,3}},0,3);
    assert(p.length==3 && p.left==1 && p.right==2);
}
~~~
{% endraw %}
