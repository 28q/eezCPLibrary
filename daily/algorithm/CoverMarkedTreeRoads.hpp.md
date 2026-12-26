---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CoverMarkedTreeRoads.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverMarkedTreeRoads.hpp
  bundledCode: "#line 2 \"daily/algorithm/CoverMarkedTreeRoads.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CoverMarkedTreeRoads.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CoverMarkedTreeRoads.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> cover_marked_tree_roads(const\
    \ std::vector<int>&parent,const std::vector<int>&marked_parent_edge){\n    using\
    \ namespace transport_detail;check(parent.size()==marked_parent_edge.size());bits(marked_parent_edge);if(parent.empty())return\
    \ {};Tree t(parent);check(!marked_parent_edge[t.root]);\n    std::vector<bool>hit(t.n);std::vector<int>out;for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;\n        if(marked_parent_edge[v]&&!hit[v]){hit[v]=true;out.push_back(v);}if(parent[v]>=0&&hit[v])hit[parent[v]]=true;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverMarkedTreeRoads.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CoverMarkedTreeRoads.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ cover_marked_tree_roads(const std::vector<int>&parent,const std::vector<int>&marked_parent_edge){\n\
    \    using namespace transport_detail;check(parent.size()==marked_parent_edge.size());bits(marked_parent_edge);if(parent.empty())return\
    \ {};Tree t(parent);check(!marked_parent_edge[t.root]);\n    std::vector<bool>hit(t.n);std::vector<int>out;for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;\n        if(marked_parent_edge[v]&&!hit[v]){hit[v]=true;out.push_back(v);}if(parent[v]>=0&&hit[v])hit[parent[v]]=true;}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CoverMarkedTreeRoads.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CoverMarkedTreeRoads.hpp
layout: document
title: "\u6839\u3078\u5411\u304B\u3046\u8DEF\u7DDA\u3067\u5168\u8981\u70B9\u691C\u8FBA\
  \u3092\u8986\u3046\u6700\u5C11\u306E\u7D42\u70B9\u3092\u9078\u3076"
---

## 問題

木の指定辺をすべて通るよう、根から選んだ頂点までの経路を取る。選ぶ頂点数が最少の集合を返す。

## API

`cover_marked_tree_roads(parent, marked_parent_edge)` は終点の 0 始まり番号列。辺フラグは子の添字を使い、根に対応する値は 0。対象辺なしなら空。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

指定された辺へ、根からの経路を通すには、子側の部分木に少なくとも一つの終点が必要。帰りがけで子孫に終点がなく、親辺が指定なら現在頂点を一つ選ぶ。ここで必要な一つをどこに置いても祖先の指定辺を覆う効果は同じで、各追加の下界に重複はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CoverMarkedTreeRoads.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((cover_marked_tree_roads({-1,0,1,0},{0,1,1,0})==std::vector<int>{2}));
}
~~~
{% endraw %}
