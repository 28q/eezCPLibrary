---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch07.cpp
    title: tests/sequence_transport/batch07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LatestPassengerBoarding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatestPassengerBoarding.hpp
  bundledCode: "#line 2 \"daily/algorithm/LatestPassengerBoarding.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatestPassengerBoarding.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LatestPassengerBoarding.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LatestPassengerBoarding.hpp\"\
    \n#include <optional>\n#include <set>\nnamespace eez::daily {\n// Distinct existing\
    \ passenger arrivals; buses have identical positive capacity.\ninline std::optional<std::int64_t>\
    \ latest_passenger_boarding(std::vector<int> departures,\n                   \
    \                                          std::vector<int> passengers, int capacity,\n\
    \                                                             int earliest = 0)\
    \ {\n    using namespace transport_detail;\n    check(capacity > 0);\n    std::sort(departures.begin(),\
    \ departures.end());\n    std::sort(passengers.begin(), passengers.end());\n \
    \   check(std::adjacent_find(passengers.begin(), passengers.end()) == passengers.end());\n\
    \    if (departures.empty())\n        return std::nullopt;\n    std::size_t i\
    \ = 0;\n    int used = 0;\n    for (int t : departures) {\n        used = 0;\n\
    \        while (i < passengers.size() && passengers[i] <= t && used < capacity)\
    \ {\n            ++i;\n            ++used;\n        }\n    }\n    std::int64_t\
    \ ans = used == capacity ? std::int64_t(passengers[i - 1]) - 1 : departures.back();\n\
    \    while (i && passengers[i - 1] > ans)\n        --i;\n    while (i && passengers[i\
    \ - 1] == ans) {\n        --i;\n        --ans;\n    }\n    if (ans < earliest)\n\
    \        return std::nullopt;\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatestPassengerBoarding.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LatestPassengerBoarding.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <set>\nnamespace\
    \ eez::daily {\n// Distinct existing passenger arrivals; buses have identical\
    \ positive capacity.\ninline std::optional<std::int64_t> latest_passenger_boarding(std::vector<int>\
    \ departures,\n                                                             std::vector<int>\
    \ passengers, int capacity,\n                                                \
    \             int earliest = 0) {\n    using namespace transport_detail;\n   \
    \ check(capacity > 0);\n    std::sort(departures.begin(), departures.end());\n\
    \    std::sort(passengers.begin(), passengers.end());\n    check(std::adjacent_find(passengers.begin(),\
    \ passengers.end()) == passengers.end());\n    if (departures.empty())\n     \
    \   return std::nullopt;\n    std::size_t i = 0;\n    int used = 0;\n    for (int\
    \ t : departures) {\n        used = 0;\n        while (i < passengers.size() &&\
    \ passengers[i] <= t && used < capacity) {\n            ++i;\n            ++used;\n\
    \        }\n    }\n    std::int64_t ans = used == capacity ? std::int64_t(passengers[i\
    \ - 1]) - 1 : departures.back();\n    while (i && passengers[i - 1] > ans)\n \
    \       --i;\n    while (i && passengers[i - 1] == ans) {\n        --i;\n    \
    \    --ans;\n    }\n    if (ans < earliest)\n        return std::nullopt;\n  \
    \  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LatestPassengerBoarding.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LatestPassengerBoarding.hpp
layout: document
title: "\u5BB9\u91CF\u4ED8\u304D\u6642\u523B\u9806\u5272\u5F53\u306B\u8FFD\u52A0\u3067\
  \u304D\u308B\u8981\u7D20\u306E\u6700\u9045\u5230\u7740\u6642\u523B"
---

## 問題

各便の発車時刻、共通定員、既存客の相異なる到着時刻に対し、既存客と同時刻を避けて乗車できる追加客の最も遅い時刻を求める。

## API

`latest_passenger_boarding(departures,passengers,capacity,earliest=0)` は最遅の時刻、下限以降になければ `nullopt`を返す。

時刻は整数。各便は到着順に定員まで乗せる。同時刻の発車可。

## 計算量

B はバス数、N は既存客数。 時間 $O(B\log B+N\log N)$、領域 $O(B+N)$。

## なぜ正しいか

最後の便に余裕があれば発車時刻、満員なら最後に乗れた客の直前が候補上限。その時刻以下で既存客がいない最大時刻を後ろ向きに探す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LatestPassengerBoarding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=latest_passenger_boarding({10,20},{2,17,18,19},2); assert(t && *t==16);
}
~~~
{% endraw %}
