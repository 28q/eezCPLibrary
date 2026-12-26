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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLeafInspectionTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedLeafInspectionTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrescribedLeafInspectionTour.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLeafInspectionTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PrescribedLeafInspectionTour.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ prescribed_leaf_inspection_tour(const std::vector<int>&parent,const std::vector<int>&leaves){\n\
    \    using namespace transport_detail;if(parent.empty()){check(leaves.empty());return\
    \ std::vector<int>{};}Tree t(parent);int n=t.n,count=size(leaves.size());\n  \
    \  std::vector<int>lo(n,count),hi(n,-1),num(n);for(int i=0;i<count;++i){int v=leaves[i];check(v>=0&&v<n&&t.child[v].empty()&&num[v]==0);lo[v]=hi[v]=i;num[v]=1;}\n\
    \    for(int i=0;i<n;++i)if(t.child[i].empty())check(num[i]==1);\n    for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v]){num[v]+=num[u];lo[v]=std::min(lo[v],lo[u]);hi[v]=std::max(hi[v],hi[u]);}\n\
    \        if(hi[v]-lo[v]+1!=num[v])return std::nullopt;\n        std::sort(t.child[v].begin(),t.child[v].end(),[&](int\
    \ a,int b){return lo[a]<lo[b];});}\n    std::vector<int>route{t.root};std::vector<std::pair<int,std::size_t>>stack{{t.root,0}};while(!stack.empty()){auto&[v,i]=stack.back();\n\
    \        if(i<t.child[v].size()){int u=t.child[v][i++];route.push_back(u);stack.emplace_back(u,0);}\n\
    \        else{stack.pop_back();if(!stack.empty())route.push_back(stack.back().first);}}\n\
    \    return route;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedLeafInspectionTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedLeafInspectionTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> prescribed_leaf_inspection_tour(const\
    \ std::vector<int>&parent,const std::vector<int>&leaves){\n    using namespace\
    \ transport_detail;if(parent.empty()){check(leaves.empty());return std::vector<int>{};}Tree\
    \ t(parent);int n=t.n,count=size(leaves.size());\n    std::vector<int>lo(n,count),hi(n,-1),num(n);for(int\
    \ i=0;i<count;++i){int v=leaves[i];check(v>=0&&v<n&&t.child[v].empty()&&num[v]==0);lo[v]=hi[v]=i;num[v]=1;}\n\
    \    for(int i=0;i<n;++i)if(t.child[i].empty())check(num[i]==1);\n    for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v]){num[v]+=num[u];lo[v]=std::min(lo[v],lo[u]);hi[v]=std::max(hi[v],hi[u]);}\n\
    \        if(hi[v]-lo[v]+1!=num[v])return std::nullopt;\n        std::sort(t.child[v].begin(),t.child[v].end(),[&](int\
    \ a,int b){return lo[a]<lo[b];});}\n    std::vector<int>route{t.root};std::vector<std::pair<int,std::size_t>>stack{{t.root,0}};while(!stack.empty()){auto&[v,i]=stack.back();\n\
    \        if(i<t.child[v].size()){int u=t.child[v][i++];route.push_back(u);stack.emplace_back(u,0);}\n\
    \        else{stack.pop_back();if(!stack.empty())route.push_back(stack.back().first);}}\n\
    \    return route;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PrescribedLeafInspectionTour.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrescribedLeafInspectionTour.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u8449\u306E\u8A2A\u554F\u9806\u3067\u3069\u306E\u9053\
  \u8DEF\u3082\u5F80\u5FA9\u4E00\u56DE\u3060\u3051\u4F7F\u3046\u5DE1\u56DE\u8DEF\u3092\
  \u4F5C\u308B"
---

## 問題

根付き木と葉の順に対し、根に戻り全辺をちょうど二度通り、各葉を指定順に訪れる歩道を構成する。

## API

`prescribed_leaf_inspection_tour(parent, leaves)`。`leaves` は根付き木で子がない頂点の順列（単頂点の木では根だけ）。無効な葉一覧は `invalid_argument`、順序制約で旅程がないときは `nullopt`。

## 計算量

$N$ 頂点に対し時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

親辺を二回しか通れないので、一度入った子部分木のすべての葉はその部分木を出る前に処理する必要がある。従って各部分木の葉の通し番号は連続区間でなければならない。逆にこれが全頂点で成り立つなら、各親で最小葉番号順に子を巡る深さ優先の往復が指定順を満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedLeafInspectionTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=prescribed_leaf_inspection_tour({-1,0,0,1},{2,3});
    assert(r && *r==std::vector<int>({0,2,0,1,3,1,0}));
}
~~~
{% endraw %}
