---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumAdjacentTierGrouping.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumAdjacentTierGrouping.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumAdjacentTierGrouping.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumAdjacentTierGrouping.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MaximumAdjacentTierGrouping.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct AdjacentTierPlan{int\
    \ groups;std::vector<int> tier;};\ninline std::optional<AdjacentTierPlan> maximum_adjacent_tier_grouping(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> col(n,-1),d(n,-1);AdjacentTierPlan result{0,std::vector<int>(n)};\n\
    \    for(int s=0;s<n;++s)if(col[s]<0){std::vector<int> component{s};col[s]=0;\n\
    \        for(std::size_t j=0;j<component.size();++j){int v=component[j];for(int\
    \ u:g[v]){if(col[u]<0){col[u]=col[v]^1;component.push_back(u);}else if(col[u]==col[v])return\
    \ std::nullopt;}}\n        int diameter=-1;\n        for(int r:component){std::vector<int>\
    \ q{r};d[r]=0;\n            for(std::size_t j=0;j<q.size();++j){int v=q[j];for(int\
    \ u:g[v])if(d[u]<0){d[u]=d[v]+1;q.push_back(u);}}\n            if(d[q.back()]>diameter){diameter=d[q.back()];for(int\
    \ v:component)result.tier[v]=result.groups+d[v];}\n            for(int v:component)d[v]=-1;\n\
    \        }\n        result.groups+=diameter+1;\n    }\n    return result;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumAdjacentTierGrouping.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumAdjacentTierGrouping.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct AdjacentTierPlan{int groups;std::vector<int>\
    \ tier;};\ninline std::optional<AdjacentTierPlan> maximum_adjacent_tier_grouping(int\
    \ n,const std::vector<std::pair<int,int>>& edges){\n    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [a,b]:edges){check(a>=0 && a<n && b>=0 && b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int> col(n,-1),d(n,-1);AdjacentTierPlan result{0,std::vector<int>(n)};\n\
    \    for(int s=0;s<n;++s)if(col[s]<0){std::vector<int> component{s};col[s]=0;\n\
    \        for(std::size_t j=0;j<component.size();++j){int v=component[j];for(int\
    \ u:g[v]){if(col[u]<0){col[u]=col[v]^1;component.push_back(u);}else if(col[u]==col[v])return\
    \ std::nullopt;}}\n        int diameter=-1;\n        for(int r:component){std::vector<int>\
    \ q{r};d[r]=0;\n            for(std::size_t j=0;j<q.size();++j){int v=q[j];for(int\
    \ u:g[v])if(d[u]<0){d[u]=d[v]+1;q.push_back(u);}}\n            if(d[q.back()]>diameter){diameter=d[q.back()];for(int\
    \ v:component)result.tier[v]=result.groups+d[v];}\n            for(int v:component)d[v]=-1;\n\
    \        }\n        result.groups+=diameter+1;\n    }\n    return result;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumAdjacentTierGrouping.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumAdjacentTierGrouping.hpp
layout: document
title: "\u96A3\u63A5\u9802\u70B9\u306E\u6574\u6570\u30E9\u30D9\u30EB\u5DEE\u304C1\u3068\
  \u306A\u308B\u6700\u5927\u5C64\u6570"
---

## 問題

無向道路網の駅を連続する空でない層に分け、道路の両端の層差を必ず 1 とする。可能な最大層数と割当を求める。

## API

`maximum_adjacent_tier_grouping(n, edges)`。駅は 0 始まり。層番号も 0 始まりで欠番なし。

## 計算量

時間 $O(\sum_C |C|(|C|+|E_C|))$、空間 $O(N+M)$。

## なぜ正しいか

辺ごとに層が 1 違うから奇閉路は不可。各連結成分では層幅は直径以下である。二部グラフならどの始点からの BFS 層も全辺の差がちょうど 1 になり、直径の端を選べば直径+1 層を達成する。成分間は層範囲を横に並べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumAdjacentTierGrouping.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=maximum_adjacent_tier_grouping(4,{{0,1},{1,2}});
    assert(p && p->groups==4);
}
~~~
{% endraw %}
