---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch04.cpp
    title: tests/sequence_transport/batch04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRefuelStops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRefuelStops.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoadRefuelStops.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRefuelStops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRefuelStops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RoadRefuelStops.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <tuple>\nnamespace eez::daily\
    \ {\n// Unlimited tank, one unit of fuel per distance. Every used station transfers\
    \ its entire supply once.\ninline std::optional<std::vector<int>>\nroad_refuel_stops(std::uint32_t\
    \ goal, std::uint32_t initial,\n                  std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> stations) {\n    using namespace transport_detail;\n    int\
    \ n = size(stations.size());\n    std::vector<std::tuple<unsigned, unsigned, int>>\
    \ s;\n    for (int i = 0; i < n; ++i) {\n        auto [p, f] = stations[i];\n\
    \        check(p <= goal);\n        s.emplace_back(p, f, i);\n    }\n    std::sort(s.begin(),\
    \ s.end());\n    std::priority_queue<std::pair<unsigned, int>> pool;\n    U reach\
    \ = initial;\n    std::size_t j = 0;\n    std::vector<int> ans;\n    while (reach\
    \ < goal) {\n        while (j < s.size() && std::get<0>(s[j]) <= reach) {\n  \
    \          auto [p, f, id] = s[j++];\n            (void)p;\n            if (f)\n\
    \                pool.emplace(f, id);\n        }\n        if (pool.empty())\n\
    \            return std::nullopt;\n        auto [fuel, id] = pool.top();\n   \
    \     pool.pop();\n        reach += fuel;\n        ans.push_back(id);\n    }\n\
    \    std::sort(ans.begin(), ans.end(), [&](int u, int v) {\n        return std::pair{stations[u].first,\
    \ u} < std::pair{stations[v].first, v};\n    });\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRefuelStops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRefuelStops.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <tuple>\nnamespace eez::daily {\n// Unlimited tank, one unit of fuel\
    \ per distance. Every used station transfers its entire supply once.\ninline std::optional<std::vector<int>>\n\
    road_refuel_stops(std::uint32_t goal, std::uint32_t initial,\n               \
    \   std::span<const std::pair<std::uint32_t, std::uint32_t>> stations) {\n   \
    \ using namespace transport_detail;\n    int n = size(stations.size());\n    std::vector<std::tuple<unsigned,\
    \ unsigned, int>> s;\n    for (int i = 0; i < n; ++i) {\n        auto [p, f] =\
    \ stations[i];\n        check(p <= goal);\n        s.emplace_back(p, f, i);\n\
    \    }\n    std::sort(s.begin(), s.end());\n    std::priority_queue<std::pair<unsigned,\
    \ int>> pool;\n    U reach = initial;\n    std::size_t j = 0;\n    std::vector<int>\
    \ ans;\n    while (reach < goal) {\n        while (j < s.size() && std::get<0>(s[j])\
    \ <= reach) {\n            auto [p, f, id] = s[j++];\n            (void)p;\n \
    \           if (f)\n                pool.emplace(f, id);\n        }\n        if\
    \ (pool.empty())\n            return std::nullopt;\n        auto [fuel, id] =\
    \ pool.top();\n        pool.pop();\n        reach += fuel;\n        ans.push_back(id);\n\
    \    }\n    std::sort(ans.begin(), ans.end(), [&](int u, int v) {\n        return\
    \ std::pair{stations[u].first, u} < std::pair{stations[v].first, v};\n    });\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoadRefuelStops.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoadRefuelStops.hpp
layout: document
title: "\u71C3\u6599\u5207\u308C\u3092\u907F\u3051\u3066\u505C\u8ECA\u3059\u308B\u88DC\
  \u7D66\u5730\u70B9\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

## 問題

直線路の終点、初期燃料、途中の駅ごとの位置と供給量が与えられる。進む距離だけ燃料を消費し、容量無制限で走るときの最少補給停車数を求める。

## API

`road_refuel_stops(goal,initial,stations)` は最少停車の駅番号列、または到達不能を返す。

非負の uint32_t 座標と燃料。駅は任意順でよく、0から終点までにあること。同じ座標の複数駅を別の停車と数える。返す駅番号は実際の走行順。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

到達可能な範囲にあった駅は、必要になるまで採否を保留できる。もう進めないとき、そのうち供給量が最大の未使用駅を1つ選ぶと、同じ停車数で到達できる最遠点が最大になる。選んだ駅を最後に位置順に並べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadRefuelStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> stations{ {3,5},{5,3}};
    auto p=road_refuel_stops(8,3,stations);assert(p && *p==std::vector<int>{0});
}
~~~
{% endraw %}
