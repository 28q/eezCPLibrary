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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailyOpenRoadMigration.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyOpenRoadMigration.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailyOpenRoadMigration.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyOpenRoadMigration.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DailyOpenRoadMigration.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int> daily_open_road_arrivals(std::span<const\
    \ std::pair<std::int64_t,std::int64_t>> intervals,\n        std::span<const std::pair<std::int64_t,std::int64_t>>\
    \ journeys){\n    using namespace transport_detail;int days=size(intervals.size());for(auto\
    \ [l,r]:intervals)check(l<=r);\n    std::vector<int>out;out.reserve(journeys.size());for(auto\
    \ [x,t]:journeys){\n        int day=x==t?0:-1;for(int j=0;j<days&&day==-1;++j){auto\
    \ [l,r]=intervals[j];if(l<=x&&x<=r){\n            x=std::clamp(t,l,r);if(x==t)day=j+1;}}out.push_back(day);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyOpenRoadMigration.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailyOpenRoadMigration.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<int> daily_open_road_arrivals(std::span<const std::pair<std::int64_t,std::int64_t>>\
    \ intervals,\n        std::span<const std::pair<std::int64_t,std::int64_t>> journeys){\n\
    \    using namespace transport_detail;int days=size(intervals.size());for(auto\
    \ [l,r]:intervals)check(l<=r);\n    std::vector<int>out;out.reserve(journeys.size());for(auto\
    \ [x,t]:journeys){\n        int day=x==t?0:-1;for(int j=0;j<days&&day==-1;++j){auto\
    \ [l,r]=intervals[j];if(l<=x&&x<=r){\n            x=std::clamp(t,l,r);if(x==t)day=j+1;}}out.push_back(day);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DailyOpenRoadMigration.hpp
  requiredBy:
  - tests/sequence_transport/official2_04.cpp
  - tests/sequence_transport/batch2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailyOpenRoadMigration.hpp
layout: document
title: "\u6642\u523B\u4ED8\u304D\u9589\u533A\u9593\u5185\u81EA\u7531\u79FB\u52D5\u306E\
  \u8907\u6570\u9802\u70B9\u5BFE\u6700\u65E9\u5230\u9054\u6642\u523B"
---

## 問題

各日に指定された閉区間内なら移動自由。複数の出発点・行先に対して最も早い到着日を求める。

## API

`daily_open_road_arrivals(intervals,journeys)`。各要素は `int64_t` の対。出発点と目的地が同じなら 0、到着不能なら -1、それ以外は 1 始まりの日番号。座標系は離散・負値とも可。

## 計算量

日数 $D$、旅客数 $K$ として時間 $O(DK+D+K)$、出力以外の補助空間 $O(1)$。

## なぜ正しいか

右を目指すなら各日終了時に可能な限り右（目的地より先へは行かない）にいるのが支配的である。今の最遠点を含まない区間はそれより先の到達を増やさないからである。左向きも対称。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DailyOpenRoadMigration.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=std::pair<std::int64_t,std::int64_t>;std::vector<P>open{{1,5},{4,9}},q{{1,8},{9,1}};
    assert((daily_open_road_arrivals(open,q)==std::vector<int>{2,-1}));
}
~~~
{% endraw %}
