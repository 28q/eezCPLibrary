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
    path: tests/sequence_transport/batch2_16.cpp
    title: tests/sequence_transport/batch2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_16.cpp
    title: tests/sequence_transport/official2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTagSurvival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreeTagSurvival.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingTreeTagSurvival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTagSurvival.hpp.html\n\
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
    }\n}\n#line 4 \"daily/algorithm/AlternatingTreeTagSurvival.hpp\"\n\nnamespace\
    \ eez::daily {\ninline int alternating_tree_tag_survival(const std::vector<int>&\
    \ p,int runner,int pursuer){\n    using namespace transport_detail;Tree t(p);check(runner!=pursuer);\n\
    \    auto u=tree_hops(t,p,runner),v=tree_hops(t,p,pursuer);int best=0;\n    for(int\
    \ i=0;i<t.n;++i)if(u.distance[i]<v.distance[i])best=std::max(best,v.distance[i]-1);\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreeTagSurvival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTagSurvival.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily {\ninline int\
    \ alternating_tree_tag_survival(const std::vector<int>& p,int runner,int pursuer){\n\
    \    using namespace transport_detail;Tree t(p);check(runner!=pursuer);\n    auto\
    \ u=tree_hops(t,p,runner),v=tree_hops(t,p,pursuer);int best=0;\n    for(int i=0;i<t.n;++i)if(u.distance[i]<v.distance[i])best=std::max(best,v.distance[i]-1);\n\
    \    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingTreeTagSurvival.hpp
  requiredBy:
  - tests/sequence_transport/official2_16.cpp
  - tests/sequence_transport/batch2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingTreeTagSurvival.hpp
layout: document
title: "\u4EA4\u4E92\u4E00\u6B69\u306E\u6728\u4E0A\u8FFD\u8DE1\u30B2\u30FC\u30E0\u306E\
  \u6700\u5927\u751F\u5B58\u6642\u9593"
---

## 問題

木の異なる初期駅から逃走側と追跡側が交互に必ず一歩動く。最適に行動した場合、捕まるまでに追跡側が移動する回数を求める。

## API

`alternating_tree_tag_survival(parent, runner, pursuer)`。異なる初期駅を指定。逃走が先手で、両者は停止不可、どちらの手で同じ頂点に来ても終了。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

追跡者が常に一意の道を詰めると、逃走者が先着できる領域から外へは逃げられない。逃走側はこの領域内で追跡開始地点から最遠の葉を目指すことで上限に達する。葉では停止できず、距離の偶奇に応じて捕まるのは追跡手中またはその次の逃走手中になる。いずれも追跡側の移動回数は最遠距離から 1 引いた値。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingTreeTagSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(alternating_tree_tag_survival({-1,0,1,2},2,0)==2);
}
~~~
{% endraw %}
