---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformForkClosure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformForkClosure.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformForkClosure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformForkClosure.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformForkClosure.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<long double,int>\
    \ uniform_fork_closure(int n,std::span<const std::pair<int,int>>arcs,int start){\n\
    \    using namespace transport_detail;check(start>=0&&start<n);int m=size(arcs.size());std::vector<std::vector<int>>g(n);\n\
    \    for(int i=0;i<m;++i){auto [u,v]=arcs[i];check(u>=0&&u<v&&v<n);g[u].push_back(i);}\n\
    \    std::vector<long double> e(n),p(n);for(int u=n-2;u>=0;--u){check(!g[u].empty());long\
    \ double sum=0;\n        for(int id:g[u])sum+=e[arcs[id].second];\n        e[u]=1+sum/g[u].size();}\n\
    \    p[start]=1;std::pair<long double,int>res{e[start],-1};\n    for(int u=start;u<n-1;++u){long\
    \ double share=p[u]/g[u].size();int worst=g[u].front();for(int id:g[u]){\n   \
    \         int v=arcs[id].second;p[v]+=share;if(e[v]>e[arcs[worst].second])worst=id;}\n\
    \        if(g[u].size()>1){long double delta=(e[arcs[worst].second]-(e[u]-1))/(g[u].size()-1);\n\
    \            long double val=e[start]-p[u]*delta;if(val<res.first)res={val,worst};}}\n\
    \    return res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformForkClosure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformForkClosure.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<long double,int> uniform_fork_closure(int n,std::span<const\
    \ std::pair<int,int>>arcs,int start){\n    using namespace transport_detail;check(start>=0&&start<n);int\
    \ m=size(arcs.size());std::vector<std::vector<int>>g(n);\n    for(int i=0;i<m;++i){auto\
    \ [u,v]=arcs[i];check(u>=0&&u<v&&v<n);g[u].push_back(i);}\n    std::vector<long\
    \ double> e(n),p(n);for(int u=n-2;u>=0;--u){check(!g[u].empty());long double sum=0;\n\
    \        for(int id:g[u])sum+=e[arcs[id].second];\n        e[u]=1+sum/g[u].size();}\n\
    \    p[start]=1;std::pair<long double,int>res{e[start],-1};\n    for(int u=start;u<n-1;++u){long\
    \ double share=p[u]/g[u].size();int worst=g[u].front();for(int id:g[u]){\n   \
    \         int v=arcs[id].second;p[v]+=share;if(e[v]>e[arcs[worst].second])worst=id;}\n\
    \        if(g[u].size()>1){long double delta=(e[arcs[worst].second]-(e[u]-1))/(g[u].size()-1);\n\
    \            long double val=e[start]-p[u]*delta;if(val<res.first)res={val,worst};}}\n\
    \    return res;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformForkClosure.hpp
  requiredBy:
  - tests/sequence_transport/official2_04.cpp
  - tests/sequence_transport/batch2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformForkClosure.hpp
layout: document
title: "DAG\u306E\u7B49\u78BA\u7387\u51FA\u8FBA\u9078\u629E\u3067\u4E00\u8FBA\u307E\
  \u3067\u9664\u53BB\u3057\u305F\u3068\u304D\u306E\u6700\u5C0F\u671F\u5F85\u5230\u9054\
  \u624B\u6570"
---

## 問題

各非終点で出辺を等確率に選ぶ前向き道路網。行き止まりを作らず一本まで閉鎖した場合の最少期待手数と辺。

## API

`uniform_fork_closure(n,arcs,start)`。全道路は頂点番号の昇順で、頂点 $N-1$ だけが終点、他の頂点には少なくとも一本の出辺が必要。`(long doubleの期待値,辺ID)` を返し、閉鎖不要なら `-1`。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

後ろ向き DP で各都市からの期待残距離 $E$、順向き DP で各都市への到達確率 $p$ を計算する。分岐 $u$ で閉鎖するなら $E$ が最大の行先を消せばよい。そのとき変化する始点の期待値は $p_u$ とその分岐点での局所的な減少量の積。DAG なので閉鎖によって $p_u$ や行先以降の期待値は変わらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformForkClosure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{0,2},{1,2}};
    auto p=uniform_fork_closure(3,e,0);assert(p.first==1 && p.second==0);
}
~~~
{% endraw %}
