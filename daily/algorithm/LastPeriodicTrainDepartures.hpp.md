---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastPeriodicTrainDepartures.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPeriodicTrainDepartures.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastPeriodicTrainDepartures.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastPeriodicTrainDepartures.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LastPeriodicTrainDepartures.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RepeatingTrain{int from,to;std::uint32_t first,period,count,ride;};\n\
    inline std::vector<std::optional<std::uint64_t>> last_periodic_train_departures(int\
    \ n,const std::vector<RepeatingTrain>& schedules,int target,\n    std::uint64_t\
    \ deadline=std::numeric_limits<std::uint64_t>::max()){\n    using namespace transport_detail;check(target>=0&&target<n);std::vector<std::vector<RepeatingTrain>>in(n);\n\
    \    for(auto e:schedules){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);if(e.count)in[e.to].push_back(e);}\n\
    \    std::vector<std::optional<U>>d(n);d[target]=deadline;std::priority_queue<std::pair<U,int>>q;q.emplace(deadline,target);\n\
    \    while(!q.empty()){auto [time,v]=q.top();q.pop();if(d[v]!=time)continue;\n\
    \        for(auto e:in[v]){if(U(e.first)+e.ride>time)continue;\n            U\
    \ idx=e.period?std::min<U>(e.count-1,(time-e.ride-e.first)/e.period):0;\n    \
    \        U depart=U(e.first)+idx*e.period;if(!d[e.from]||*d[e.from]<depart){d[e.from]=depart;q.emplace(depart,e.from);}}}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPeriodicTrainDepartures.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastPeriodicTrainDepartures.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct RepeatingTrain{int from,to;std::uint32_t\
    \ first,period,count,ride;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ last_periodic_train_departures(int n,const std::vector<RepeatingTrain>& schedules,int\
    \ target,\n    std::uint64_t deadline=std::numeric_limits<std::uint64_t>::max()){\n\
    \    using namespace transport_detail;check(target>=0&&target<n);std::vector<std::vector<RepeatingTrain>>in(n);\n\
    \    for(auto e:schedules){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);if(e.count)in[e.to].push_back(e);}\n\
    \    std::vector<std::optional<U>>d(n);d[target]=deadline;std::priority_queue<std::pair<U,int>>q;q.emplace(deadline,target);\n\
    \    while(!q.empty()){auto [time,v]=q.top();q.pop();if(d[v]!=time)continue;\n\
    \        for(auto e:in[v]){if(U(e.first)+e.ride>time)continue;\n            U\
    \ idx=e.period?std::min<U>(e.count-1,(time-e.ride-e.first)/e.period):0;\n    \
    \        U depart=U(e.first)+idx*e.period;if(!d[e.from]||*d[e.from]<depart){d[e.from]=depart;q.emplace(depart,e.from);}}}\n\
    \    return d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LastPeriodicTrainDepartures.hpp
  requiredBy:
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/batch2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastPeriodicTrainDepartures.hpp
layout: document
title: "\u5468\u671F\u7684\u6642\u523B\u4ED8\u304D\u8FBA\u3067\u7D42\u70B9\u3078\u306E\
  \u5230\u7740\u671F\u9650\u3092\u6E80\u305F\u3059\u6700\u9045\u51FA\u767A\u6642\u523B"
---

## 問題

起点・周期・本数で表される有向列車便を乗り継ぎ、期限までに目的地に達する各駅の最も遅い出発時刻を求める。

## API

`last_periodic_train_departures(n, schedules, target, deadline=UINT64_MAX)`。`RepeatingTrain{from,to,first,period,count,ride}` は符号なし 32 bit の時刻係数。周期 0 は同じ時刻に重なる便、本数 0 は運休。乗継時間は 0。

## 計算量

$N$ 駅、$M$ 種の便に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。運行本数を展開しない。

## なぜ正しいか

次の駅に時刻 $D$ までに着けばよいとき、到着が $D$ 以下の最後の運行番号は等差列の切り下げで求まる。逆向きに最も遅い時刻から確定する。各接続を一駅さかのぼると時刻は増えず、遅い締切なら早い締切で使えた便も選べるので、未確定の駅から改善されることはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LastPeriodicTrainDepartures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=last_periodic_train_departures(3,{{0,1,2,3,4,1},{1,2,9,0,1,2}},2,14);
    assert(t[0]==8 && t[1]==9);
}
~~~
{% endraw %}
