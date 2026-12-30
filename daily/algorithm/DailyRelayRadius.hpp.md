---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_02.cpp
    title: tests/sequence_transport/official2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailyRelayRadius.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyRelayRadius.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailyRelayRadius.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyRelayRadius.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DailyRelayRadius.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct DailyRelayRoad { int u,v;std::uint32_t length; };\ninline std::vector<int>\
    \ daily_relay_radius(int n,std::span<const DailyRelayRoad> roads,\n          \
    \   std::span<const int> seeds,std::span<const std::uint32_t> budgets) {\n   \
    \ using namespace transport_detail;check(n>=0);size(budgets.size());\n    using\
    \ Item=std::pair<std::uint64_t,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<>>;\n\
    \    std::vector<std::vector<std::pair<int,std::uint32_t>>> adj(n);\n    for(auto\
    \ [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);adj[a].emplace_back(b,w);adj[b].emplace_back(a,w);}\n\
    \    Heap future;std::vector<int> day(n,-1);\n    for(int s:seeds){check(s>=0&&s<n);if(day[s]!=-1)continue;day[s]=0;\n\
    \        for(auto [v,w]:adj[s])future.emplace(w,v);}\n    for(std::size_t d=0;d<budgets.size();++d){\n\
    \        const std::uint64_t limit=budgets[d];Heap today;\n        while(!future.empty()&&future.top().first<=limit){today.push(future.top());future.pop();}\n\
    \        while(!today.empty()){\n            auto [cost,v]=today.top();today.pop();if(day[v]!=-1)continue;day[v]=static_cast<int>(d+1);\n\
    \            for(auto [u,w]:adj[v])if(day[u]==-1){\n                if(cost+w<=limit)today.emplace(cost+w,u);\n\
    \                future.emplace(w,u);\n            }\n        }\n    }\n    return\
    \ day;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyRelayRadius.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailyRelayRadius.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct DailyRelayRoad { int u,v;std::uint32_t\
    \ length; };\ninline std::vector<int> daily_relay_radius(int n,std::span<const\
    \ DailyRelayRoad> roads,\n             std::span<const int> seeds,std::span<const\
    \ std::uint32_t> budgets) {\n    using namespace transport_detail;check(n>=0);size(budgets.size());\n\
    \    using Item=std::pair<std::uint64_t,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<>>;\n\
    \    std::vector<std::vector<std::pair<int,std::uint32_t>>> adj(n);\n    for(auto\
    \ [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n);adj[a].emplace_back(b,w);adj[b].emplace_back(a,w);}\n\
    \    Heap future;std::vector<int> day(n,-1);\n    for(int s:seeds){check(s>=0&&s<n);if(day[s]!=-1)continue;day[s]=0;\n\
    \        for(auto [v,w]:adj[s])future.emplace(w,v);}\n    for(std::size_t d=0;d<budgets.size();++d){\n\
    \        const std::uint64_t limit=budgets[d];Heap today;\n        while(!future.empty()&&future.top().first<=limit){today.push(future.top());future.pop();}\n\
    \        while(!today.empty()){\n            auto [cost,v]=today.top();today.pop();if(day[v]!=-1)continue;day[v]=static_cast<int>(d+1);\n\
    \            for(auto [u,w]:adj[v])if(day[u]==-1){\n                if(cost+w<=limit)today.emplace(cost+w,u);\n\
    \                future.emplace(w,u);\n            }\n        }\n    }\n    return\
    \ day;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DailyRelayRadius.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  - tests/sequence_transport/official2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailyRelayRadius.hpp
layout: document
title: "\u65E5\u5225\u8DDD\u96E2\u95BE\u5024\u3067\u53CD\u5FA9\u3059\u308B\u591A\u59CB\
  \u70B9\u30B0\u30E9\u30D5\u5230\u9054\u306E\u521D\u56DE\u6642\u523B"
---

## 問題

辺に非負の長さを持つ無向交通網と初期拠点が与えられる。各日の開始時の全拠点から、その日の予算距離以内の頂点を次の拠点に加える。各頂点が初めて拠点になる日を求める。

## API

`daily_relay_radius(n,roads,seeds,budgets)`。辺は `{u,v,length}`、予算・長さは非負32ビット整数。初期拠点は0日目、未到達は −1。同じ日に新しく到達した地点では予算がリセットされない。

## 計算量

頂点数 $N$、辺数 $M$、日数 $D$ に対し $O(N+D+M\log M)$ 時間、$O(N+M)$ 補助領域。

## なぜ正しいか

翌日の候補には既存拠点からの1辺目の長さだけを保存し、その日の予算以下を取り出す。当日は、残り行程を距離順に処理して初到達日を確定する。新拠点からの辺は当日分には消費距離を加えて、翌日用には辺の長さだけで登録する。各辺は定数回しか登録しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DailyRelayRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<DailyRelayRoad> a{{0,1,2},{1,2,2}};
    assert(daily_relay_radius(3,a,std::vector<int>{0},std::vector<unsigned>{3,2})==std::vector<int>({0,1,2}));
}
~~~
{% endraw %}
