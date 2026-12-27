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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStepTreeStopWitness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStepTreeStopWitness.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactStepTreeStopWitness.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStepTreeStopWitness.hpp.html\n\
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
    }\n}\n#line 4 \"daily/algorithm/ExactStepTreeStopWitness.hpp\"\n#include <tuple>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> exact_step_tree_stop_witness(const\
    \ std::vector<int>& p,const std::vector<std::pair<int,std::uint32_t>>& queries){\n\
    \    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back(),b=tree_hops(t,p,a).order.back(),q=size(queries.size());\n\
    \    std::vector<std::vector<int>> ask(t.n);for(int i=0;i<q;++i){int v=queries[i].first;check(v>=0\
    \ && v<t.n);ask[v].push_back(i);}std::vector<int> ans(q,-1);\n    for(int start:{a,b}){std::vector<int>\
    \ path;std::vector<std::tuple<int,int,bool>> st{{start,-1,false}};\n        while(!st.empty()){auto[v,prev,exit]=st.back();st.pop_back();if(exit){path.pop_back();continue;}path.push_back(v);\n\
    \            for(int i:ask[v])if(queries[i].second<path.size())ans[i]=path[path.size()-1-queries[i].second];\n\
    \            st.emplace_back(v,prev,true);if(p[v]>=0 && p[v]!=prev)st.emplace_back(p[v],v,false);for(int\
    \ u:t.child[v])if(u!=prev)st.emplace_back(u,v,false);}}\n    return ans;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStepTreeStopWitness.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStepTreeStopWitness.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n#include <tuple>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::vector<int> exact_step_tree_stop_witness(const\
    \ std::vector<int>& p,const std::vector<std::pair<int,std::uint32_t>>& queries){\n\
    \    using namespace transport_detail;Tree t(p);int a=tree_hops(t,p,t.root).order.back(),b=tree_hops(t,p,a).order.back(),q=size(queries.size());\n\
    \    std::vector<std::vector<int>> ask(t.n);for(int i=0;i<q;++i){int v=queries[i].first;check(v>=0\
    \ && v<t.n);ask[v].push_back(i);}std::vector<int> ans(q,-1);\n    for(int start:{a,b}){std::vector<int>\
    \ path;std::vector<std::tuple<int,int,bool>> st{{start,-1,false}};\n        while(!st.empty()){auto[v,prev,exit]=st.back();st.pop_back();if(exit){path.pop_back();continue;}path.push_back(v);\n\
    \            for(int i:ask[v])if(queries[i].second<path.size())ans[i]=path[path.size()-1-queries[i].second];\n\
    \            st.emplace_back(v,prev,true);if(p[v]>=0 && p[v]!=prev)st.emplace_back(p[v],v,false);for(int\
    \ u:t.child[v])if(u!=prev)st.emplace_back(u,v,false);}}\n    return ans;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExactStepTreeStopWitness.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactStepTreeStopWitness.hpp
layout: document
title: "\u660E\u793A\u3057\u305F\u6728\u306E\u4E57\u8ECA\u99C5\u304B\u3089\u6307\u5B9A\
  \u6B69\u6570\u306B\u3042\u308B\u505C\u8ECA\u99C5"
---

## 問題

木の各問い合わせ (u,k) に対し、u から単純路でちょうど k 辺離れた駅を一つ返す。存在しなければその旨を返す。

## API

`exact_step_tree_stop_witness(parent,queries)`。`(駅,k)` の $k$ は非負 32 bit。$k=0$ は乗車駅自身を返す。

## 計算量

時間・空間 $O(N+Q)$。

## なぜ正しいか

木の直径の二端のうち少なくとも一つは任意の駅からの最遠点になる。よって $k$ 歩の駅が存在するなら、いずれかの直径端への一本道の途中で見つかる。各端を根にした走査中の祖先列から $k$ 段上を参照する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactStepTreeStopWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=exact_step_tree_stop_witness({-1,0,1,2},{{0,3},{1,5}});
    assert((q==std::vector<int>{3,-1}));
}
~~~
{% endraw %}
