---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeTreeBlockers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeTreeBlockers.hpp
  bundledCode: "#line 2 \"daily/algorithm/EscapeTreeBlockers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeTreeBlockers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/EscapeTreeBlockers.hpp\"\
    \n#include <queue>\n\nnamespace eez::daily {\ninline std::vector<int> escape_tree_blockers(std::span<const\
    \ int> parent) {\n    transport_detail::Tree tree(parent);int n=tree.n;\n    std::vector<int>\
    \ leaf(n,-1),d(n);std::queue<int> q;\n    for(int i=0;i<n;++i)if(tree.child[i].size()+(parent[i]!=-1)<=1){leaf[i]=i;q.push(i);}\n\
    \    auto visit=[&](int u,int v){if(v>=0&&leaf[v]==-1){d[v]=d[u]+1;leaf[v]=leaf[u];q.push(v);}};\n\
    \    while(!q.empty()){int u=q.front();q.pop();visit(u,parent[u]);for(int v:tree.child[u])visit(u,v);}\n\
    \    std::vector<int> chosen; q.push(tree.root);\n    while(!q.empty()){\n   \
    \     int u=q.front();q.pop();\n        if(d[u]<=tree.depth[u]){chosen.push_back(leaf[u]);continue;}\n\
    \        for(int v:tree.child[u])q.push(v);\n    }\n    return chosen;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeTreeBlockers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeTreeBlockers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> escape_tree_blockers(std::span<const int> parent)\
    \ {\n    transport_detail::Tree tree(parent);int n=tree.n;\n    std::vector<int>\
    \ leaf(n,-1),d(n);std::queue<int> q;\n    for(int i=0;i<n;++i)if(tree.child[i].size()+(parent[i]!=-1)<=1){leaf[i]=i;q.push(i);}\n\
    \    auto visit=[&](int u,int v){if(v>=0&&leaf[v]==-1){d[v]=d[u]+1;leaf[v]=leaf[u];q.push(v);}};\n\
    \    while(!q.empty()){int u=q.front();q.pop();visit(u,parent[u]);for(int v:tree.child[u])visit(u,v);}\n\
    \    std::vector<int> chosen; q.push(tree.root);\n    while(!q.empty()){\n   \
    \     int u=q.front();q.pop();\n        if(d[u]<=tree.depth[u]){chosen.push_back(leaf[u]);continue;}\n\
    \        for(int v:tree.child[u])q.push(v);\n    }\n    return chosen;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EscapeTreeBlockers.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EscapeTreeBlockers.hpp
layout: document
title: "\u6728\u306E\u8FFD\u8DE1\u30B2\u30FC\u30E0\u3067\u59CB\u70B9\u304B\u3089\u5168\
  \u8449\u3078\u306E\u8131\u51FA\u3092\u9632\u3050\u6700\u5C11\u8FFD\u8DE1\u5074\u59CB\
  \u70B9\u6570"
---

## 問題

無向木の指定頂点に逃げ駒があり、どれかの葉に到達すれば脱出する。選んだ葉から止め駒が同速で出発し、同じ場所に同時に着けば止められる。脱出を防げる最少の葉集合を求める。

## API

`escape_tree_blockers(parent)` の根が逃げ駒の出発点。`parent[root]==-1`、残りは親 ID。葉は無向次数1以下。最初から葉にいる場合、その葉に1個置く。出力は実際に止め駒を置く葉 ID 列。

## 計算量

$N$ 頂点について $O(N)$ 時間・領域。

## なぜ正しいか

全葉からの同時 BFS で最近葉までの距離を出す。根から進んで初めて「最近葉が逃げ駒より遅くない」頂点に当たれば、その最近葉からそこを塞ぎ、子孫探索を打ち切る。親ではこの不等式が成立しなかったので最近葉はこの部分木内にある。逆に、この部分木の外からは境界頂点に間に合わず、部分木内に1つも止め駒がなければ逃げ駒はそのまま葉に着ける。境界部分木は互いに素なので選んだ個数が最少。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EscapeTreeBlockers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,2};
    auto b=escape_tree_blockers(p);assert(b.size()==2);
}
~~~
{% endraw %}
