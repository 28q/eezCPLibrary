---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoadLaneChanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadLaneChanges.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoadLaneChanges.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadLaneChanges.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadLaneChanges.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RoadLaneChanges.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Obstacles as forbidden lane\
    \ masks, any sideways jump into an open lane at the CURRENT column.\ninline std::optional<int>\
    \ road_lane_changes(std::span<const int> blocked, int lanes, int start_lane) {\n\
    \    using namespace transport_detail;\n    check(lanes > 0 && lanes <= 30 &&\
    \ 0 <= start_lane && start_lane < lanes && !blocked.empty());\n    for (int x\
    \ : blocked)\n        check(x >= 0 && unsigned(x) < (1u << lanes));\n    if (blocked.front()\
    \ >> start_lane & 1)\n        return std::nullopt;\n    int inf = std::numeric_limits<int>::max();\n\
    \    std::vector<int> dp(lanes, inf);\n    dp[start_lane] = 0;\n    for (int mask\
    \ : blocked) {\n        for (int j = 0; j < lanes; ++j)\n            if (mask\
    \ >> j & 1)\n                dp[j] = inf;\n        int best = *std::min_element(dp.begin(),\
    \ dp.end());\n        if (best == inf)\n            return std::nullopt;\n   \
    \     for (int j = 0; j < lanes; ++j)\n            if (!(mask >> j & 1))\n   \
    \             dp[j] = std::min(dp[j], best + 1);\n    }\n    return *std::min_element(dp.begin(),\
    \ dp.end());\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadLaneChanges.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadLaneChanges.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// Obstacles as forbidden lane masks, any sideways jump into an open lane\
    \ at the CURRENT column.\ninline std::optional<int> road_lane_changes(std::span<const\
    \ int> blocked, int lanes, int start_lane) {\n    using namespace transport_detail;\n\
    \    check(lanes > 0 && lanes <= 30 && 0 <= start_lane && start_lane < lanes &&\
    \ !blocked.empty());\n    for (int x : blocked)\n        check(x >= 0 && unsigned(x)\
    \ < (1u << lanes));\n    if (blocked.front() >> start_lane & 1)\n        return\
    \ std::nullopt;\n    int inf = std::numeric_limits<int>::max();\n    std::vector<int>\
    \ dp(lanes, inf);\n    dp[start_lane] = 0;\n    for (int mask : blocked) {\n \
    \       for (int j = 0; j < lanes; ++j)\n            if (mask >> j & 1)\n    \
    \            dp[j] = inf;\n        int best = *std::min_element(dp.begin(), dp.end());\n\
    \        if (best == inf)\n            return std::nullopt;\n        for (int\
    \ j = 0; j < lanes; ++j)\n            if (!(mask >> j & 1))\n                dp[j]\
    \ = std::min(dp[j], best + 1);\n    }\n    return *std::min_element(dp.begin(),\
    \ dp.end());\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoadLaneChanges.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoadLaneChanges.hpp
layout: document
title: "\u969C\u5BB3\u4F4D\u7F6E\u4ED8\u304D\u591A\u72B6\u614B\u306E\u524D\u9032\u8CBB\
  \u75280\u30FB\u72B6\u614B\u5909\u66F4\u8CBB\u75281\u306E\u6700\u77ED\u8DEF"
---

## 問題

同方向に続く車線ごとの障害物と開始車線に対し、前進は無料、同じ地点内で開いている任意車線への横移動は1として最少横移動数を求める。

## API

`road_lane_changes(blocked,lanes,start_lane)` は最少回数、不能なら `nullopt`を返す。

各地点の障害物はビットマスク。車線数は1から30。終点ではいずれの車線でもよい。

## 計算量

N は地点数、L は車線数。 時間 $O(NL)$、領域 $O(L)$。

## なぜ正しいか

前地点から同じ車線に進める状態だけをまず残す。1地点で横移動を2回以上する必要はなく、最良車線から他の全開放車線へ1回で移れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadLaneChanges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=road_lane_changes(std::vector<int>{0,2,0},3,1); assert(a && *a==1);
}
~~~
{% endraw %}
