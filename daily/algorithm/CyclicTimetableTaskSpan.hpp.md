---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_16.cpp
    title: tests/sequence_transport/batch2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_16.cpp
    title: tests/sequence_transport/official2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTimetableTaskSpan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicTimetableTaskSpan.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicTimetableTaskSpan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTimetableTaskSpan.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CyclicTimetableTaskSpan.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct CyclicTaskSchedule{std::uint64_t\
    \ span;std::vector<std::uint64_t> time;};\ninline CyclicTaskSchedule cyclic_timetable_task_span(std::uint32_t\
    \ period,const std::vector<std::uint32_t>& phase,const std::vector<std::pair<int,int>>&\
    \ before){\n    using namespace transport_detail;int n=size(phase.size());check(period>0);for(auto\
    \ x:phase)check(x<period);\n    std::vector<std::vector<int>> out(n);std::vector<std::size_t>\
    \ indeg(n);\n    for(auto [a,b]:before){check(a>=0 && a<n && b>=0 && b<n);out[a].push_back(b);++indeg[b];}\n\
    \    std::vector<int> sources;for(int i=0;i<n;++i)if(!indeg[i])sources.push_back(i);\n\
    \    auto q=sources;for(std::size_t i=0;i<q.size();++i)for(int u:out[q[i]])if(--indeg[u]==0)q.push_back(u);\n\
    \    check(size(q.size())==n);if(!n)return {0,{}};\n    auto delay=[&](int a,int\
    \ b){return (U(phase[b])+period-phase[a])%period;};std::vector<U> duration(n);\n\
    \    for(auto it=q.rbegin();it!=q.rend();++it){int a=*it;for(int b:out[a])duration[a]=std::max(duration[a],delay(a,b)+duration[b]);}\n\
    \    std::sort(sources.begin(),sources.end(),[&](int a,int b){return phase[a]<phase[b];});U\
    \ finish=0;\n    for(int v:sources)finish=std::max(finish,phase[v]+duration[v]);\n\
    \    U best=std::numeric_limits<U>::max(),start=0;\n    for(std::size_t i=0;i<sources.size();){auto\
    \ h=phase[sources[i]];\n        if(finish-h<best){best=finish-h;start=h;}\n  \
    \      do{int v=sources[i++];finish=std::max(finish,U(phase[v])+period+duration[v]);}while(i<sources.size()\
    \ && phase[sources[i]]==h);\n    }\n    std::vector<U> times(n);for(int v:sources)times[v]=U(phase[v])+(phase[v]<start?period:0);\n\
    \    for(int a:q)for(int b:out[a])times[b]=std::max(times[b],times[a]+delay(a,b));\n\
    \    return {best,times};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicTimetableTaskSpan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicTimetableTaskSpan.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct CyclicTaskSchedule{std::uint64_t span;std::vector<std::uint64_t> time;};\n\
    inline CyclicTaskSchedule cyclic_timetable_task_span(std::uint32_t period,const\
    \ std::vector<std::uint32_t>& phase,const std::vector<std::pair<int,int>>& before){\n\
    \    using namespace transport_detail;int n=size(phase.size());check(period>0);for(auto\
    \ x:phase)check(x<period);\n    std::vector<std::vector<int>> out(n);std::vector<std::size_t>\
    \ indeg(n);\n    for(auto [a,b]:before){check(a>=0 && a<n && b>=0 && b<n);out[a].push_back(b);++indeg[b];}\n\
    \    std::vector<int> sources;for(int i=0;i<n;++i)if(!indeg[i])sources.push_back(i);\n\
    \    auto q=sources;for(std::size_t i=0;i<q.size();++i)for(int u:out[q[i]])if(--indeg[u]==0)q.push_back(u);\n\
    \    check(size(q.size())==n);if(!n)return {0,{}};\n    auto delay=[&](int a,int\
    \ b){return (U(phase[b])+period-phase[a])%period;};std::vector<U> duration(n);\n\
    \    for(auto it=q.rbegin();it!=q.rend();++it){int a=*it;for(int b:out[a])duration[a]=std::max(duration[a],delay(a,b)+duration[b]);}\n\
    \    std::sort(sources.begin(),sources.end(),[&](int a,int b){return phase[a]<phase[b];});U\
    \ finish=0;\n    for(int v:sources)finish=std::max(finish,phase[v]+duration[v]);\n\
    \    U best=std::numeric_limits<U>::max(),start=0;\n    for(std::size_t i=0;i<sources.size();){auto\
    \ h=phase[sources[i]];\n        if(finish-h<best){best=finish-h;start=h;}\n  \
    \      do{int v=sources[i++];finish=std::max(finish,U(phase[v])+period+duration[v]);}while(i<sources.size()\
    \ && phase[sources[i]]==h);\n    }\n    std::vector<U> times(n);for(int v:sources)times[v]=U(phase[v])+(phase[v]<start?period:0);\n\
    \    for(int a:q)for(int b:out[a])times[b]=std::max(times[b],times[a]+delay(a,b));\n\
    \    return {best,times};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CyclicTimetableTaskSpan.hpp
  requiredBy:
  - tests/sequence_transport/batch2_16.cpp
  - tests/sequence_transport/official2_16.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicTimetableTaskSpan.hpp
layout: document
title: "\u5DE1\u56DE\u6642\u8A08\u306E\u5B9F\u884C\u6642\u523B\u3068\u524D\u63D0\u8DEF\
  \u304B\u3089\u5168\u5DE5\u7A0B\u306E\u6700\u77ED\u5E45"
---

## 問題

各作業の実行可能な周回時計の時刻と有向非巡回な先行関係に対し、全作業を行う最も短い時間幅を求める。

## API

`cyclic_timetable_task_span(period, phase, before)` は `{span, time}`。各時刻位相は $[0,P)$、同時刻で先行順に実行可能。空入力の幅は 0。閉路は不正。

## 計算量

始点数 $S$ として時間 $O(N+M+S\log S)$、空間 $O(N+M)$。

## なぜ正しいか

各辺の最短待ち時間は終点位相から始点位相を引いたものを周期で正規化した値。DAG の最長経路長で、各始点から必要な時間を得る。最初の作業を始点の位相から選び、各始点の初回時刻に最長経路長を足した最大を取る。位相を昇順に動かすと通過済みの始点だけが一周期遅れる。最良の開始時刻から DAG をもう一度順走すれば具体的な時刻が復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicTimetableTaskSpan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=cyclic_timetable_task_span(10,{8,2,4},{{0,1},{1,2}});
    assert(r.span==6 && r.time[1]==12);
}
~~~
{% endraw %}
