---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedWeightDownchainPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedWeightDownchainPartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/BoundedWeightDownchainPartition.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedWeightDownchainPartition.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/BoundedWeightDownchainPartition.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<int>>>\
    \ bounded_weight_downchain_partition(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ w,int len,std::uint64_t cap) {\n    using namespace transport_detail;\n    Tree\
    \ t(p);check(w.size()==p.size() && len>0);\n    for(auto x:w)check(x>0);\n   \
    \ std::vector<int> reach(t.n),next(t.n,-1);std::vector<U> before(t.n);\n    std::vector<std::pair<int,U>>\
    \ stack{{t.root,0}};\n    while(!stack.empty()){\n        auto [v,s]=stack.back();stack.pop_back();\n\
    \        if(w[v]>cap)return std::nullopt;\n        int d=t.depth[v];before[d]=s;U\
    \ total=s+w[v],low=total>cap?total-cap:0;\n        int first=int(std::lower_bound(before.begin(),before.begin()+d+1,low)-before.begin());\n\
    \        reach[v]=std::max(first,d-len+1);\n        for(int u:t.child[v])stack.emplace_back(u,total);\n\
    \    }\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n        int\
    \ v=*it,choose=-1;\n        for(int u:t.child[v])if(reach[u]<=t.depth[v] && (choose<0\
    \ || reach[u]<reach[choose]))choose=u;\n        if(choose>=0){next[v]=choose;reach[v]=reach[choose];}\n\
    \    }\n    std::vector<std::vector<int>> paths;\n    for(int v:t.order)if(v==t.root\
    \ || next[p[v]]!=v){\n        paths.emplace_back();for(int u=v;u!=-1;u=next[u])paths.back().push_back(u);\n\
    \    }\n    return paths;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedWeightDownchainPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedWeightDownchainPartition.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<std::vector<int>>>\
    \ bounded_weight_downchain_partition(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ w,int len,std::uint64_t cap) {\n    using namespace transport_detail;\n    Tree\
    \ t(p);check(w.size()==p.size() && len>0);\n    for(auto x:w)check(x>0);\n   \
    \ std::vector<int> reach(t.n),next(t.n,-1);std::vector<U> before(t.n);\n    std::vector<std::pair<int,U>>\
    \ stack{{t.root,0}};\n    while(!stack.empty()){\n        auto [v,s]=stack.back();stack.pop_back();\n\
    \        if(w[v]>cap)return std::nullopt;\n        int d=t.depth[v];before[d]=s;U\
    \ total=s+w[v],low=total>cap?total-cap:0;\n        int first=int(std::lower_bound(before.begin(),before.begin()+d+1,low)-before.begin());\n\
    \        reach[v]=std::max(first,d-len+1);\n        for(int u:t.child[v])stack.emplace_back(u,total);\n\
    \    }\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n        int\
    \ v=*it,choose=-1;\n        for(int u:t.child[v])if(reach[u]<=t.depth[v] && (choose<0\
    \ || reach[u]<reach[choose]))choose=u;\n        if(choose>=0){next[v]=choose;reach[v]=reach[choose];}\n\
    \    }\n    std::vector<std::vector<int>> paths;\n    for(int v:t.order)if(v==t.root\
    \ || next[p[v]]!=v){\n        paths.emplace_back();for(int u=v;u!=-1;u=next[u])paths.back().push_back(u);\n\
    \    }\n    return paths;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/BoundedWeightDownchainPartition.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedWeightDownchainPartition.hpp
layout: document
title: "\u9802\u70B9\u6570\u30FB\u91CD\u307F\u548C\u306B\u4E0A\u9650\u304C\u3042\u308B\
  \u6839\u4ED8\u304D\u6728\u306E\u4E0B\u5411\u304D\u30D1\u30B9\u5206\u89E3"
---

## 問題

正の荷重を持つ根付き木を、頂点数・荷重和に上限がある下降路へ分割する。必要な下降路の最小本数と分割を求める。

## API

`bounded_weight_downchain_partition(parent, weights, length_limit, sum_limit)`。重みは正の `uint32_t`、頂点数上限は正。各路を上から順に返す。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

各末端から許容される最浅深さを祖先上の累積和で求める。部分木を下から処理し、子に残った鎖のうち接続可能で最も浅くまで伸びるものを一つ継ぐ。継がず新しい鎖を始める選択は、上でその新しい鎖を切れば現在の節約 1 本で相殺できる。継ぐ選択どうしでは最浅まで達するものが将来の接続をすべて包含する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedWeightDownchainPartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=bounded_weight_downchain_partition({-1,0,1},{2,2,2},3,4);
    assert(x && x->size()==2);
}
~~~
{% endraw %}
