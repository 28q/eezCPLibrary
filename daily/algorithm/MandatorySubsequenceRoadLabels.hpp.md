---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_06.cpp
    title: tests/sequence_transport/batch2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_06.cpp
    title: tests/sequence_transport/official2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MandatorySubsequenceRoadLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatorySubsequenceRoadLabels.hpp
  bundledCode: "#line 2 \"daily/algorithm/MandatorySubsequenceRoadLabels.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MandatorySubsequenceRoadLabels.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MandatorySubsequenceRoadLabels.hpp\"\
    \n#include <deque>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ mandatory_road_prefix(std::span<const int>labels,std::span<const std::pair<int,int>>arcs,int\
    \ s,std::span<const int>pattern){\n    using namespace transport_detail;int n=size(labels.size()),k=size(pattern.size());check(s>=0&&s<n);\n\
    \    std::vector<std::vector<int>>g(n);for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}\n\
    \    std::vector<int>d(n,-1);std::deque<std::pair<int,int>>q;d[s]=k>0&&labels[s]==pattern[0];q.emplace_back(d[s],s);\n\
    \    while(!q.empty()){auto [p,u]=q.front();q.pop_front();if(d[u]!=p)continue;\n\
    \        for(int v:g[u]){bool inc=p<k&&labels[v]==pattern[p];int x=p+inc;\n  \
    \          if(d[v]<0||x<d[v]){d[v]=x;if(inc)q.emplace_back(x,v);else q.emplace_front(x,v);}}}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatorySubsequenceRoadLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MandatorySubsequenceRoadLabels.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::vector<int> mandatory_road_prefix(std::span<const\
    \ int>labels,std::span<const std::pair<int,int>>arcs,int s,std::span<const int>pattern){\n\
    \    using namespace transport_detail;int n=size(labels.size()),k=size(pattern.size());check(s>=0&&s<n);\n\
    \    std::vector<std::vector<int>>g(n);for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}\n\
    \    std::vector<int>d(n,-1);std::deque<std::pair<int,int>>q;d[s]=k>0&&labels[s]==pattern[0];q.emplace_back(d[s],s);\n\
    \    while(!q.empty()){auto [p,u]=q.front();q.pop_front();if(d[u]!=p)continue;\n\
    \        for(int v:g[u]){bool inc=p<k&&labels[v]==pattern[p];int x=p+inc;\n  \
    \          if(d[v]<0||x<d[v]){d[v]=x;if(inc)q.emplace_back(x,v);else q.emplace_front(x,v);}}}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MandatorySubsequenceRoadLabels.hpp
  requiredBy:
  - tests/sequence_transport/official2_06.cpp
  - tests/sequence_transport/batch2_06.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MandatorySubsequenceRoadLabels.hpp
layout: document
title: "\u5168\u5230\u9054\u7D4C\u8DEF\u3067\u6307\u5B9A\u30E9\u30D9\u30EB\u5217\u306E\
  \u63A5\u982D\u8F9E\u304C\u90E8\u5206\u5217\u3068\u306A\u308B\u6700\u5927\u9577"
---

## 問題

頂点列の標識と指定部分列に対して、各終点へのどの経路でも先頭何個の標識が順に現れるか。

## API

`mandatory_road_prefix(labels,arcs,start,pattern)` は指定頂点から各頂点について、すべての経路に部分列として含まれる `pattern` の最大接頭辞長。頂点標識は `int`、開始点を含み、有向道を使用。到達不能は -1。

## 計算量

時間 $O(N+M)$、空間 $O(N+M)$。

## なぜ正しいか

各経路で部分列を先頭から貪欲に照合する。ある都市で照合済み長が小さい方は、その後どの道を選んでも大きい方以下にとどまるため最小値一つで十分。各遷移の増分は 0/1 で、増分は負にならないため 0–1 BFS で最小値が確定する。経路中の閉路を除くと照合済み長は増えないので単純路に限っても答えは同じ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MandatorySubsequenceRoadLabels.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>labels{1,2,1,3},word{1,2};std::vector<std::pair<int,int>>e{{0,1},{0,2},{1,3},{2,3}};
    assert(mandatory_road_prefix(labels,e,0,word)[3]==1);
}
~~~
{% endraw %}
