---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch06.cpp
    title: tests/sequence_transport/batch06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParcelPickupDeliveryTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParcelPickupDeliveryTour.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParcelPickupDeliveryTour.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParcelPickupDeliveryTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParcelPickupDeliveryTour.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ParcelPickupDeliveryTour.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\nstruct ParcelTour\
    \ {\n    std::uint64_t distance;\n    std::vector<std::pair<int, bool>> visits;\n\
    };\n// Distinct requests (pickup,drop), unit size; even equal-coordinate service\
    \ events are explicit.\ninline std::optional<ParcelTour>\nparcel_pickup_delivery_tour(std::span<const\
    \ std::pair<std::int32_t, std::int32_t>> parcels,\n                          \
    \  std::int32_t start, std::int32_t goal, int capacity) {\n    using namespace\
    \ transport_detail;\n    check(capacity >= 0);\n    if (parcels.size() > 10)\n\
    \        throw std::length_error(\"parcel tour: ten parcels maximum\");\n    int\
    \ n = int(parcels.size());\n    auto dist = [](std::int64_t x, std::int64_t y)\
    \ { return U(std::max(x - y, y - x)); };\n    if (!n)\n        return ParcelTour{dist(start,\
    \ goal), {}};\n    if (!capacity)\n        return std::nullopt;\n    std::vector<int>\
    \ pow{1};\n    std::vector<std::int32_t> x(2 * n + 1);\n    for (int i = 0; i\
    \ < n; ++i) {\n        pow.push_back(3 * pow.back());\n        x[i] = parcels[i].first;\n\
    \        x[i + n] = parcels[i].second;\n    }\n    x.back() = start;\n    const\
    \ int masks = pow.back(), cols = 2 * n + 1;\n    const U inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> dp(masks * cols, inf);\n    std::vector<unsigned char> prev(masks\
    \ * cols);\n    dp[2 * n] = 0;\n    for (int m = 0; m < masks - 1; ++m) {\n  \
    \      int load = 0;\n        for (int i = 0; i < n; ++i)\n            load +=\
    \ m / pow[i] % 3 == 1;\n        for (int i = 0; i < n; ++i) {\n            int\
    \ d = m / pow[i] % 3;\n            if (d == 2 || (d == 0 && load >= capacity))\n\
    \                continue;\n            int v = i + d * n, to = (m + pow[i]) *\
    \ cols + v;\n            for (int j = 0; j < cols; ++j)\n                if (dp[m\
    \ * cols + j] != inf) {\n                    U cost = dp[m * cols + j] + dist(x[j],\
    \ x[v]);\n                    if (cost < dp[to]) {\n                        dp[to]\
    \ = cost;\n                        prev[to] = static_cast<unsigned char>(j);\n\
    \                    }\n                }\n        }\n    }\n    U best = inf;\n\
    \    int last = 0, m = masks - 1;\n    for (int j = 0; j < 2 * n; ++j)\n     \
    \   if (dp[m * cols + j] != inf) {\n            U cost = dp[m * cols + j] + dist(x[j],\
    \ goal);\n            if (cost < best) {\n                best = cost;\n     \
    \           last = j;\n            }\n        }\n    ParcelTour ans{best, {}};\n\
    \    while (m) {\n        int i = last % n;\n        ans.visits.emplace_back(i,\
    \ last >= n);\n        int j = prev[m * cols + last];\n        m -= pow[i];\n\
    \        last = j;\n    }\n    std::reverse(ans.visits.begin(), ans.visits.end());\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParcelPickupDeliveryTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParcelPickupDeliveryTour.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\nstruct ParcelTour {\n    std::uint64_t distance;\n   \
    \ std::vector<std::pair<int, bool>> visits;\n};\n// Distinct requests (pickup,drop),\
    \ unit size; even equal-coordinate service events are explicit.\ninline std::optional<ParcelTour>\n\
    parcel_pickup_delivery_tour(std::span<const std::pair<std::int32_t, std::int32_t>>\
    \ parcels,\n                            std::int32_t start, std::int32_t goal,\
    \ int capacity) {\n    using namespace transport_detail;\n    check(capacity >=\
    \ 0);\n    if (parcels.size() > 10)\n        throw std::length_error(\"parcel\
    \ tour: ten parcels maximum\");\n    int n = int(parcels.size());\n    auto dist\
    \ = [](std::int64_t x, std::int64_t y) { return U(std::max(x - y, y - x)); };\n\
    \    if (!n)\n        return ParcelTour{dist(start, goal), {}};\n    if (!capacity)\n\
    \        return std::nullopt;\n    std::vector<int> pow{1};\n    std::vector<std::int32_t>\
    \ x(2 * n + 1);\n    for (int i = 0; i < n; ++i) {\n        pow.push_back(3 *\
    \ pow.back());\n        x[i] = parcels[i].first;\n        x[i + n] = parcels[i].second;\n\
    \    }\n    x.back() = start;\n    const int masks = pow.back(), cols = 2 * n\
    \ + 1;\n    const U inf = std::numeric_limits<U>::max();\n    std::vector<U> dp(masks\
    \ * cols, inf);\n    std::vector<unsigned char> prev(masks * cols);\n    dp[2\
    \ * n] = 0;\n    for (int m = 0; m < masks - 1; ++m) {\n        int load = 0;\n\
    \        for (int i = 0; i < n; ++i)\n            load += m / pow[i] % 3 == 1;\n\
    \        for (int i = 0; i < n; ++i) {\n            int d = m / pow[i] % 3;\n\
    \            if (d == 2 || (d == 0 && load >= capacity))\n                continue;\n\
    \            int v = i + d * n, to = (m + pow[i]) * cols + v;\n            for\
    \ (int j = 0; j < cols; ++j)\n                if (dp[m * cols + j] != inf) {\n\
    \                    U cost = dp[m * cols + j] + dist(x[j], x[v]);\n         \
    \           if (cost < dp[to]) {\n                        dp[to] = cost;\n   \
    \                     prev[to] = static_cast<unsigned char>(j);\n            \
    \        }\n                }\n        }\n    }\n    U best = inf;\n    int last\
    \ = 0, m = masks - 1;\n    for (int j = 0; j < 2 * n; ++j)\n        if (dp[m *\
    \ cols + j] != inf) {\n            U cost = dp[m * cols + j] + dist(x[j], goal);\n\
    \            if (cost < best) {\n                best = cost;\n              \
    \  last = j;\n            }\n        }\n    ParcelTour ans{best, {}};\n    while\
    \ (m) {\n        int i = last % n;\n        ans.visits.emplace_back(i, last >=\
    \ n);\n        int j = prev[m * cols + last];\n        m -= pow[i];\n        last\
    \ = j;\n    }\n    std::reverse(ans.visits.begin(), ans.visits.end());\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ParcelPickupDeliveryTour.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParcelPickupDeliveryTour.hpp
layout: document
title: "\u5BB9\u91CF\u30FB\u958B\u59CB\u5148\u884C\u5236\u7D04\u4ED8\u304D\u5BFE\u5EA7\
  \u6A19\u8A2A\u554F\u306E\u4E00\u6B21\u5143\u6700\u77ED\u5DE1\u56DE"
---

## 問題

数直線の各荷物の集荷先・配送先と車の定員、始終点が与えられる。各荷物を必ず受け取ってから対応する配送先へ運ぶ最短距離と順序を求める。

## API

`parcel_pickup_delivery_tour(parcels,start,goal,capacity)` は最短距離・各荷物の集荷/配送イベント順を返す。

10個までの区別される荷物。1個が定員1を使用。通り過ぎるだけではサービスを実行したことにならない。visits は (荷物番号, 配送ならtrue・集荷ならfalse)。全件終了後に goal へ進む。

## 計算量

N は入力要素数。 時間 $O(N^2 3^N)$、領域 $O(N3^N)$。

## なぜ正しいか

荷物の状態は未集荷・車内・配送済の3種。全状態を3進数で表し、直前に立ち寄った地点を加えたDPを作る。車内数が定員未満なら集荷、車内なら配送を追加する。各操作で状態番号が必ず増えるので最短距離と親を順に求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParcelPickupDeliveryTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> p{std::pair{2,4},std::pair{3,5}};
    auto s=parcel_pickup_delivery_tour(p,0,5,2);assert(s && s->distance==5);
}
~~~
{% endraw %}
