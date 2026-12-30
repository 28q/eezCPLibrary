---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_01.cpp
    title: tests/sequence_transport/official2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstDeparturePassenger.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstDeparturePassenger.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstDeparturePassenger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstDeparturePassenger.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FirstDeparturePassenger.hpp\"\
    \n#include <bit>\n#include <utility>\n\nnamespace eez::daily {\nstruct PassengerTrip\
    \ { int from,to; std::int64_t depart,arrive; };\nstruct PassengerObservation {\
    \ int station=-1,trip=-1; };\nclass FirstDeparturePassenger {\n    std::vector<PassengerTrip>\
    \ rides;\n    std::vector<std::vector<std::pair<std::int64_t,int>>> out;\n   \
    \ std::vector<std::vector<int>> jump;\n    int first(int v,std::int64_t t) const\
    \ {\n        auto it=std::lower_bound(out[v].begin(),out[v].end(),std::pair{t,-1});\n\
    \        return it==out[v].end()?-1:it->second;\n    }\npublic:\n    FirstDeparturePassenger(int\
    \ n,std::span<const PassengerTrip> input):rides(input.begin(),input.end()) {\n\
    \        using namespace transport_detail;\n        check(n>=0); out.resize(n);\
    \ const int m=size(rides.size());\n        for(int i=0;i<m;++i) {\n          \
    \  auto [u,v,s,e]=rides[i]; check(0<=u && u<n && 0<=v && v<n && s<e);\n      \
    \      out[u].emplace_back(s,i);\n        }\n        for(auto& a:out) std::sort(a.begin(),a.end());\n\
    \        for(int k=0;k<static_cast<int>(std::bit_width(static_cast<unsigned>(m)));++k)\
    \ {\n            std::vector<int> level(m,-1);\n            for(int i=0;i<m;++i)\
    \ {\n                if(k==0) level[i]=first(rides[i].to,rides[i].arrive);\n \
    \               else if(int j=jump.back()[i];j>=0) level[i]=jump.back()[j];\n\
    \            }\n            jump.push_back(std::move(level));\n        }\n   \
    \ }\n    PassengerObservation observe(int v,std::int64_t start,std::int64_t at)\
    \ const {\n        transport_detail::check(v>=0 && static_cast<std::size_t>(v)<out.size()\
    \ && start<=at);\n        int id=first(v,start);\n        if(id<0 || rides[id].depart>=at)\
    \ return {v,-1};\n        for(auto it=jump.rbegin();it!=jump.rend();++it) {\n\
    \            int j=(*it)[id]; if(j>=0 && rides[j].depart<at) id=j;\n        }\n\
    \        return rides[id].arrive>=at?PassengerObservation{-1,id}:PassengerObservation{rides[id].to,-1};\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstDeparturePassenger.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstDeparturePassenger.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct PassengerTrip { int from,to; std::int64_t depart,arrive;\
    \ };\nstruct PassengerObservation { int station=-1,trip=-1; };\nclass FirstDeparturePassenger\
    \ {\n    std::vector<PassengerTrip> rides;\n    std::vector<std::vector<std::pair<std::int64_t,int>>>\
    \ out;\n    std::vector<std::vector<int>> jump;\n    int first(int v,std::int64_t\
    \ t) const {\n        auto it=std::lower_bound(out[v].begin(),out[v].end(),std::pair{t,-1});\n\
    \        return it==out[v].end()?-1:it->second;\n    }\npublic:\n    FirstDeparturePassenger(int\
    \ n,std::span<const PassengerTrip> input):rides(input.begin(),input.end()) {\n\
    \        using namespace transport_detail;\n        check(n>=0); out.resize(n);\
    \ const int m=size(rides.size());\n        for(int i=0;i<m;++i) {\n          \
    \  auto [u,v,s,e]=rides[i]; check(0<=u && u<n && 0<=v && v<n && s<e);\n      \
    \      out[u].emplace_back(s,i);\n        }\n        for(auto& a:out) std::sort(a.begin(),a.end());\n\
    \        for(int k=0;k<static_cast<int>(std::bit_width(static_cast<unsigned>(m)));++k)\
    \ {\n            std::vector<int> level(m,-1);\n            for(int i=0;i<m;++i)\
    \ {\n                if(k==0) level[i]=first(rides[i].to,rides[i].arrive);\n \
    \               else if(int j=jump.back()[i];j>=0) level[i]=jump.back()[j];\n\
    \            }\n            jump.push_back(std::move(level));\n        }\n   \
    \ }\n    PassengerObservation observe(int v,std::int64_t start,std::int64_t at)\
    \ const {\n        transport_detail::check(v>=0 && static_cast<std::size_t>(v)<out.size()\
    \ && start<=at);\n        int id=first(v,start);\n        if(id<0 || rides[id].depart>=at)\
    \ return {v,-1};\n        for(auto it=jump.rbegin();it!=jump.rend();++it) {\n\
    \            int j=(*it)[id]; if(j>=0 && rides[j].depart<at) id=j;\n        }\n\
    \        return rides[id].arrive>=at?PassengerObservation{-1,id}:PassengerObservation{rides[id].to,-1};\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FirstDeparturePassenger.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  - tests/sequence_transport/official2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstDeparturePassenger.hpp
layout: document
title: "\u6700\u65E9\u51FA\u767A\u8FBA\u3092\u9010\u6B21\u9078\u629E\u3059\u308B\u6642\
  \u523B\u4ED8\u304D\u6709\u5411\u30B0\u30E9\u30D5\u4E0A\u306E\u4F4D\u7F6E\u7167\u4F1A"
---

## 問題

発着時刻つきの便が与えられる。旅客は駅に着くたびに乗車可能な最初の便を選ぶ。出発駅・開始時刻・観測時刻から、その時点の駅または乗車中の便を求める。

対応する競技問題: [ABC212F](https://atcoder.jp/contests/abc212/tasks/abc212_f)。

## API

`FirstDeparturePassenger(n,trips).observe(station,start,at)` は `PassengerObservation{station,trip}` を返す。使わない側は −1。駅と便 ID は0始まり、便は入力順。出発ラベル $s$・到着ラベル $e$ は実時刻 $s+0.5,e+0.5$ を表し、整数時刻に観測する。同じ出発ラベルの候補は小さい便 ID 優先。到着と同時の乗継を許す。`start<=at`、`s<e` が必要。

## 計算量

便数を $M$、駅数を $N$ として構築は時間・領域 $O(N+M\log M)$、各観測は $O(\log M)$ 時間。

## なぜ正しいか

出発時刻順に駅別の便を並べると、各便の次に乗る便は到着駅の下限探索で一意に決まる。乗継では出発ラベルが真に増える。ダブリングで観測時刻より前に発車した最後の便へ進み、その到着ラベルと観測時刻を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstDeparturePassenger.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<PassengerTrip> a{{0,1,2,4},{1,2,4,7}};
    FirstDeparturePassenger p(3,a);
    assert(p.observe(0,0,2).station==0 && p.observe(0,0,4).trip==0);
    assert(p.observe(0,0,5).trip==1 && p.observe(0,0,8).station==2);
}
~~~
{% endraw %}
