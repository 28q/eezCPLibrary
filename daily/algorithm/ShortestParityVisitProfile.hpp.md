---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestParityVisitProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestParityVisitProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/ShortestParityVisitProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestParityVisitProfile.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ShortestParityVisitProfile.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> shortest_parity_visit_profile(int\
    \ n,const std::vector<std::pair<int,int>>& roads){\n    using namespace transport_detail;check(n>=0);if(n>18)throw\
    \ std::length_error(\"parity itinerary state limit\");\n    std::vector<std::vector<int>>\
    \ g(n);for(auto[a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    int masks=1<<n;std::vector<int> dist(n*masks,-1),best(masks,-1),q;best[0]=0;\n\
    \    for(int v=0;v<n;++v){int st=(1<<v)*n+v;dist[st]=1;q.push_back(st);}\n   \
    \ for(std::size_t i=0;i<q.size();++i){int state=q[i],v=state%n,mask=state/n;if(best[mask]<0)best[mask]=dist[state];\n\
    \        for(int u:g[v]){int next=(mask^(1<<u))*n+u;if(dist[next]<0){dist[next]=dist[state]+1;q.push_back(next);}}}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestParityVisitProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestParityVisitProfile.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> shortest_parity_visit_profile(int n,const std::vector<std::pair<int,int>>&\
    \ roads){\n    using namespace transport_detail;check(n>=0);if(n>18)throw std::length_error(\"\
    parity itinerary state limit\");\n    std::vector<std::vector<int>> g(n);for(auto[a,b]:roads){check(a>=0\
    \ && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n    int masks=1<<n;std::vector<int>\
    \ dist(n*masks,-1),best(masks,-1),q;best[0]=0;\n    for(int v=0;v<n;++v){int st=(1<<v)*n+v;dist[st]=1;q.push_back(st);}\n\
    \    for(std::size_t i=0;i<q.size();++i){int state=q[i],v=state%n,mask=state/n;if(best[mask]<0)best[mask]=dist[state];\n\
    \        for(int u:g[v]){int next=(mask^(1<<u))*n+u;if(dist[next]<0){dist[next]=dist[state]+1;q.push_back(next);}}}\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ShortestParityVisitProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ShortestParityVisitProfile.hpp
layout: document
title: "\u5168\u3066\u306E\u8A2A\u554F\u5076\u5947\u30D1\u30BF\u30FC\u30F3\u3078\u306E\
  \u6700\u77ED\u99C5\u5217"
---

## 問題

無向道路網の歩道について、各駅の訪問回数の偶奇を指定する。全偶奇パターンごとに、条件を満たす最短の駅列長を求める。

## API

`shortest_parity_visit_profile(n, roads)`。無向道路、$0\le N\le18$。マスクの第 $i$ ビットは駅 $i$ の訪問回数の奇偶。駅列長は辺数ではなく訪れた駅数。

## 計算量

時間 $O((N+M)2^N)$、空間 $O(N2^N+M)$。

## なぜ正しいか

最後の駅と現在の訪問マスクだけで次の操作が決まる。開始駅を全て長さ 1 で同時に BFS し、一歩進むたび到着駅のビットだけを反転する。各マスクの最初の到達長が最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ShortestParityVisitProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((shortest_parity_visit_profile(2,{{0,1}})==std::vector<int>{0,1,1,2}));
}
~~~
{% endraw %}
