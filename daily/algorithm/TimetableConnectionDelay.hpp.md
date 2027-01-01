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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimetableConnectionDelay.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimetableConnectionDelay.hpp
  bundledCode: "#line 2 \"daily/algorithm/TimetableConnectionDelay.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TimetableConnectionDelay.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TimetableConnectionDelay.hpp\"\
    \n#include <tuple>\n\nnamespace eez::daily {\nstruct DelayProtectedTrip{int from,to;std::uint32_t\
    \ departure,arrival,min_delay;};\ninline std::vector<std::uint64_t> timetable_connection_delay(int\
    \ n,const std::vector<DelayProtectedTrip>& trips){\n    using namespace transport_detail;check(n>=0);std::vector<std::tuple<std::uint32_t,bool,std::size_t>>\
    \ events;\n    for(std::size_t i=0;i<trips.size();++i){auto e=trips[i];check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.departure<e.arrival);\n\
    \        events.emplace_back(e.departure,true,i);events.emplace_back(e.arrival,false,i);}\n\
    \    std::sort(events.begin(),events.end());std::vector<U>latest(n),delay(trips.size());\n\
    \    for(auto [t,depart,i]:events){auto e=trips[i];if(depart)delay[i]=std::max(U(t)+e.min_delay,latest[e.from])-t;\n\
    \        else latest[e.to]=std::max(latest[e.to],U(t)+delay[i]);}\n    return\
    \ delay;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimetableConnectionDelay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimetableConnectionDelay.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <tuple>\n\nnamespace eez::daily\
    \ {\nstruct DelayProtectedTrip{int from,to;std::uint32_t departure,arrival,min_delay;};\n\
    inline std::vector<std::uint64_t> timetable_connection_delay(int n,const std::vector<DelayProtectedTrip>&\
    \ trips){\n    using namespace transport_detail;check(n>=0);std::vector<std::tuple<std::uint32_t,bool,std::size_t>>\
    \ events;\n    for(std::size_t i=0;i<trips.size();++i){auto e=trips[i];check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.departure<e.arrival);\n\
    \        events.emplace_back(e.departure,true,i);events.emplace_back(e.arrival,false,i);}\n\
    \    std::sort(events.begin(),events.end());std::vector<U>latest(n),delay(trips.size());\n\
    \    for(auto [t,depart,i]:events){auto e=trips[i];if(depart)delay[i]=std::max(U(t)+e.min_delay,latest[e.from])-t;\n\
    \        else latest[e.to]=std::max(latest[e.to],U(t)+delay[i]);}\n    return\
    \ delay;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TimetableConnectionDelay.hpp
  requiredBy:
  - tests/sequence_transport/batch2_09.cpp
  - tests/sequence_transport/official2_09.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimetableConnectionDelay.hpp
layout: document
title: "\u6642\u523B\u4ED8\u304D\u8FBA\u306E\u65E2\u5B58\u63A5\u7D9A\u3092\u4FDD\u3064\
  \u9045\u5EF6\u4F1D\u64AD\u306E\u6700\u5C0F\u5024"
---

## 問題

各便に最低遅延があるとき、元の時刻表で可能だった全乗継を保つよう各便の遅延を成分別に最小化する。

## API

`timetable_connection_delay(n, trips)`。`DelayProtectedTrip{from,to,departure,arrival,min_delay}` の各時刻・最低遅延は `uint32_t`、出発 < 到着。元の到着時刻と発車時刻が同じ乗継を含む。各便の遅延は `vector<uint64_t>`。

## 計算量

$M$ 便、$N$ 駅に対して時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

便 $j$ の実発車の下限は元の発車に最低遅延を足したものと、元の時刻表上で接続可能だったすべての便の実到着の最大値である。元時刻のイベントを順に調べ、同時刻は到着を先に処理する。出発は到着より厳密に早いので、その時点の下限を達成する選択で後の制約を悪化させない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimetableConnectionDelay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=timetable_connection_delay(3,{{0,1,2,5,4},{1,2,6,8,0}});
    assert((d==std::vector<std::uint64_t>{4,3}));
}
~~~
{% endraw %}
