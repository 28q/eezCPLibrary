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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FewestCyclicBusBoardings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestCyclicBusBoardings.hpp
  bundledCode: "#line 2 \"daily/algorithm/FewestCyclicBusBoardings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FewestCyclicBusBoardings.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FewestCyclicBusBoardings.hpp\"\
    \n#include <map>\n#include <optional>\n#include <queue>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> fewest_cyclic_bus_boardings(const\
    \ std::vector<std::vector<int>>& routes,int source,int target){\n    using namespace\
    \ transport_detail;if(source==target)return std::vector<int>{};int n=size(routes.size());\n\
    \    std::map<int,std::vector<int>>at;for(int i=0;i<n;++i)for(int v:routes[i])at[v].push_back(i);\n\
    \    std::queue<int>q;std::vector<int>parent(n,-2);\n    auto board=[&](int stop,int\
    \ prev){auto it=at.find(stop);if(it==at.end())return;\n        for(int bus:it->second)if(parent[bus]==-2){parent[bus]=prev;q.push(bus);}\n\
    \        at.erase(it);};\n    board(source,-1);while(!q.empty()){int b=q.front();q.pop();for(int\
    \ s:routes[b]){\n        if(s==target){std::vector<int>path;for(int i=b;i>=0;i=parent[i])path.push_back(i);std::reverse(path.begin(),path.end());return\
    \ path;}\n        board(s,b);}}\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestCyclicBusBoardings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FewestCyclicBusBoardings.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <optional>\n#include\
    \ <queue>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>> fewest_cyclic_bus_boardings(const\
    \ std::vector<std::vector<int>>& routes,int source,int target){\n    using namespace\
    \ transport_detail;if(source==target)return std::vector<int>{};int n=size(routes.size());\n\
    \    std::map<int,std::vector<int>>at;for(int i=0;i<n;++i)for(int v:routes[i])at[v].push_back(i);\n\
    \    std::queue<int>q;std::vector<int>parent(n,-2);\n    auto board=[&](int stop,int\
    \ prev){auto it=at.find(stop);if(it==at.end())return;\n        for(int bus:it->second)if(parent[bus]==-2){parent[bus]=prev;q.push(bus);}\n\
    \        at.erase(it);};\n    board(source,-1);while(!q.empty()){int b=q.front();q.pop();for(int\
    \ s:routes[b]){\n        if(s==target){std::vector<int>path;for(int i=b;i>=0;i=parent[i])path.push_back(i);std::reverse(path.begin(),path.end());return\
    \ path;}\n        board(s,b);}}\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FewestCyclicBusBoardings.hpp
  requiredBy:
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/batch2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FewestCyclicBusBoardings.hpp
layout: document
title: "\u74B0\u72B6\u30D0\u30B9\u8DEF\u7DDA\u3092\u4E57\u308A\u7D99\u3044\u3067\u76EE\
  \u7684\u505C\u7559\u6240\u3078\u884C\u304F\u6700\u5C11\u4E57\u8ECA\u56DE\u6570"
---

## 問題

繰り返し巡回する路線の停留所列と二地点から、目的地までの乗車回数が最少の路線列を求める。

## API

`fewest_cyclic_bus_boardings(routes, source, target)`。停留所ラベルは任意の `int`、路線番号は列の添字。出発地と目的地が同じなら空の旅程が有効。異なる停留所間の移動時間は評価しない。

## 計算量

路線数を $R$、延べ停留所数を $S$、異なる停留所数を $V$ として時間 $O(R+S\log(V+2))$、空間 $O(R+S)$。

## なぜ正しいか

一度乗った環状路線上のすべての停留所へ一乗車で届く。路線を BFS し、その停留所を通る未探索の路線を次の層へ入れる。初めて訪ねた停留所の所属路線はこの時点で全て登録するから、同じ停留所の一覧を再走査する必要はない。親路線を逆にたどると最少乗車の旅程が復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FewestCyclicBusBoardings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=fewest_cyclic_bus_boardings({{10,20,30},{30,40}},10,40);
    assert(r && *r==std::vector<int>({0,1}));
}
~~~
{% endraw %}
