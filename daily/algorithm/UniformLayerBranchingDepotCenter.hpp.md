---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLayerBranchingDepotCenter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformLayerBranchingDepotCenter.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformLayerBranchingDepotCenter.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLayerBranchingDepotCenter.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\
    \n\nnamespace eez::daily::transport_detail {\nstruct TreeHops {std::vector<int>\
    \ distance,order;};\ninline TreeHops tree_hops(const Tree& t,const std::vector<int>&\
    \ parent,int start) {\n    check(start>=0 && start<t.n);\n    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/UniformLayerBranchingDepotCenter.hpp\"\n#include\
    \ <optional>\n\nnamespace eez::daily {\nstruct UniformLayerBranchingDepotCenter\
    \ {\n    static std::optional<int> find(const std::vector<int>& parent,int layers,int\
    \ minimum_children=3) {\n        using namespace transport_detail;Tree t(parent);check(layers>=1&&minimum_children>=2);\n\
    \        auto far=[](const auto&d){return int(std::max_element(d.begin(),d.end())-d.begin());};int\
    \ a=far(t.depth);auto x=tree_hops(t,parent,a).distance;\n        int b=far(x);if(x[b]!=2LL*layers)return\
    \ std::nullopt;auto y=tree_hops(t,parent,b).distance;int c=-1;\n        for(int\
    \ v=0;v<t.n;++v)if(x[v]==layers&&y[v]==layers){c=v;break;}\n        auto z=tree_hops(t,parent,c).distance;for(int\
    \ v=0;v<t.n;++v){int children=size(t.child[v].size())+(parent[v]>=0)-(c!=v);\n\
    \            if(children?(z[v]>=layers||children<minimum_children):z[v]!=layers)return\
    \ std::nullopt;}\n        return c;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformLayerBranchingDepotCenter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLayerBranchingDepotCenter.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct UniformLayerBranchingDepotCenter {\n    static std::optional<int>\
    \ find(const std::vector<int>& parent,int layers,int minimum_children=3) {\n \
    \       using namespace transport_detail;Tree t(parent);check(layers>=1&&minimum_children>=2);\n\
    \        auto far=[](const auto&d){return int(std::max_element(d.begin(),d.end())-d.begin());};int\
    \ a=far(t.depth);auto x=tree_hops(t,parent,a).distance;\n        int b=far(x);if(x[b]!=2LL*layers)return\
    \ std::nullopt;auto y=tree_hops(t,parent,b).distance;int c=-1;\n        for(int\
    \ v=0;v<t.n;++v)if(x[v]==layers&&y[v]==layers){c=v;break;}\n        auto z=tree_hops(t,parent,c).distance;for(int\
    \ v=0;v<t.n;++v){int children=size(t.child[v].size())+(parent[v]>=0)-(c!=v);\n\
    \            if(children?(z[v]>=layers||children<minimum_children):z[v]!=layers)return\
    \ std::nullopt;}\n        return c;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformLayerBranchingDepotCenter.hpp
  requiredBy:
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformLayerBranchingDepotCenter.hpp
layout: document
title: "\u5168\u8449\u306E\u6DF1\u3055\u4E00\u5B9A\u30FB\u5185\u90E8\u9802\u70B9\u306E\
  \u5B50\u6570\u4E0B\u9650\u3092\u6E80\u305F\u3059\u6728\u306E\u6839"
---

## 問題

木に対し、ある駅を根にするとすべての葉が指定した深さにあり、各内部駅が指定数以上の子を持つか判定し、可能なら中心を返す。

## API

`UniformLayerBranchingDepotCenter::find(parent,layers,minimum_children=3)` は根にすべき駅を返す。$layers\ge1$、$minimum\_children\ge2$。入力の `-1` が示す根は、答えの中心とは限らない。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

成立するなら最上位の異なる枝に深度 $k$ の葉が存在し、直径は $2k$。中心はどの直径の中点とも一致する。直径端から距離 $k$ の中点を得て根とし、深さと子数をすべての駅で直接検査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformLayerBranchingDepotCenter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,2,-1,2};
    assert(UniformLayerBranchingDepotCenter::find(p,1)==2);
}
~~~
{% endraw %}
