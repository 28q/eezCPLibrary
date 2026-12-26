---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTraversalPotionRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumTraversalPotionRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumTraversalPotionRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTraversalPotionRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinimumTraversalPotionRoute.hpp\"\
    \n\nnamespace eez::daily {\nstruct PotionRouteResult {int traversals,collected;};\n\
    inline PotionRouteResult minimum_traversal_potion_route(const std::vector<int>&\
    \ parent,const std::vector<int>& spawn){\n    using namespace transport_detail;Tree\
    \ tree(parent);int leaves=0;\n    for(auto& c:tree.child) leaves+=c.empty();\n\
    \    check(spawn.size()>=static_cast<std::size_t>(leaves));\n    for(int v:spawn)check(v>=0&&v<tree.n);\n\
    \    std::vector<int>freq(tree.n),free(tree.n);for(int i=0;i<leaves;++i)++freq[spawn[i]];\n\
    \    for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int v=*it;\n\
    \        free[v]=tree.child[v].empty();for(int w:tree.child[v])free[v]+=free[w];free[v]-=std::min(free[v],freq[v]);}\n\
    \    return {leaves,leaves-free[tree.root]};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumTraversalPotionRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumTraversalPotionRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct PotionRouteResult\
    \ {int traversals,collected;};\ninline PotionRouteResult minimum_traversal_potion_route(const\
    \ std::vector<int>& parent,const std::vector<int>& spawn){\n    using namespace\
    \ transport_detail;Tree tree(parent);int leaves=0;\n    for(auto& c:tree.child)\
    \ leaves+=c.empty();\n    check(spawn.size()>=static_cast<std::size_t>(leaves));\n\
    \    for(int v:spawn)check(v>=0&&v<tree.n);\n    std::vector<int>freq(tree.n),free(tree.n);for(int\
    \ i=0;i<leaves;++i)++freq[spawn[i]];\n    for(auto it=tree.order.rbegin();it!=tree.order.rend();++it){int\
    \ v=*it;\n        free[v]=tree.child[v].empty();for(int w:tree.child[v])free[v]+=free[w];free[v]-=std::min(free[v],freq[v]);}\n\
    \    return {leaves,leaves-free[tree.root]};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumTraversalPotionRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumTraversalPotionRoute.hpp
layout: document
title: "\u6700\u5C11\u56DE\u6570\u3067\u6728\u5168\u4F53\u3092\u8E0F\u7834\u3057\u5404\
  \u56DE\u9650\u5B9A\u306E\u85AC\u3092\u6700\u591A\u56DE\u53CE\u3059\u308B"
---

## 問題

各回は根から任意の末端まで進み、指定都市にその回だけ現れる薬を拾える。木を最少回数で覆い、その中で回収量を最大化。

## API

`minimum_traversal_potion_route(parent, spawn)` は `PotionRouteResult{traversals,collected}` を返す。各回、一つの薬が指定頂点に現れ、その回の経路上にあれば拾える。各葉へ最低 1 回訪れる。薬の列は最少回数以上必要で、それ以降の薬は使わない。根のみでも一回訪れる。

## 計算量

$N$ 頂点、薬の列長 $P$ に対して時間 $O(N+P)$、空間 $O(N)$。

## なぜ正しいか

一回で到達できる葉は一つなので、最少回数は葉数。最少回数での計画は各葉への一回ずつの割当てであり、指定時刻の薬を拾うにはその頂点の子孫にある未使用の葉と対応付ければよい。下から子孫側の薬を先に割り当て、残る葉を現在頂点の薬に使う。祖先の薬はより広い候補を持つので、これで割当ての最大個数を失わない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumTraversalPotionRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_traversal_potion_route({-1,0,0},{1,1,2});
    assert(r.traversals==2 && r.collected==1);
}
~~~
{% endraw %}
