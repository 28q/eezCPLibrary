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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DepotParcelPickup.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DepotParcelPickup.hpp
  bundledCode: "#line 2 \"daily/algorithm/DepotParcelPickup.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DepotParcelPickup.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DepotParcelPickup.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/DepotParcelPickup.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\nstruct DepotParcelPlan\
    \ {\n    std::uint64_t distance;\n    std::vector<std::vector<int>> trips;\n};\n\
    // Deliver at most K parcels on each run from 0; only the final run may end away\
    \ from 0.\ninline std::optional<DepotParcelPlan> depot_parcel_delivery(std::span<const\
    \ std::int32_t> addresses,\n                                                 \
    \           int capacity) {\n    using namespace transport_detail;\n    check(capacity\
    \ >= 0);\n    const int n = size(addresses.size());\n    std::vector<std::pair<U,\
    \ int>> a[2];\n    DepotParcelPlan ans{0, {}};\n    for (int i = 0; i < n; ++i)\n\
    \        if (addresses[i]) {\n            std::int64_t x = addresses[i];\n   \
    \         a[x > 0].emplace_back(U(x > 0 ? x : -x), i);\n        }\n    if (!capacity)\n\
    \        return a[0].empty() && a[1].empty() ? std::optional{ans} : std::nullopt;\n\
    \    U longest = 0;\n    std::size_t open = 0;\n    for (auto &side : a) {\n \
    \       std::sort(side.rbegin(), side.rend());\n        for (std::size_t i = 0;\
    \ i < side.size();) {\n            const U far = side[i].first;\n            if\
    \ (far > longest) {\n                longest = far;\n                open = ans.trips.size();\n\
    \            }\n            ans.distance += 2 * far;\n            auto &run =\
    \ ans.trips.emplace_back();\n            auto end = std::min(side.size(), i +\
    \ std::size_t(capacity));\n            while (i < end)\n                run.push_back(side[i++].second);\n\
    \            std::reverse(run.begin(), run.end());\n        }\n    }\n    if (longest)\
    \ {\n        ans.distance -= longest;\n        std::swap(ans.trips[open], ans.trips.back());\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DepotParcelPickup.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DepotParcelPickup.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\nstruct DepotParcelPlan {\n    std::uint64_t distance;\n\
    \    std::vector<std::vector<int>> trips;\n};\n// Deliver at most K parcels on\
    \ each run from 0; only the final run may end away from 0.\ninline std::optional<DepotParcelPlan>\
    \ depot_parcel_delivery(std::span<const std::int32_t> addresses,\n           \
    \                                                 int capacity) {\n    using namespace\
    \ transport_detail;\n    check(capacity >= 0);\n    const int n = size(addresses.size());\n\
    \    std::vector<std::pair<U, int>> a[2];\n    DepotParcelPlan ans{0, {}};\n \
    \   for (int i = 0; i < n; ++i)\n        if (addresses[i]) {\n            std::int64_t\
    \ x = addresses[i];\n            a[x > 0].emplace_back(U(x > 0 ? x : -x), i);\n\
    \        }\n    if (!capacity)\n        return a[0].empty() && a[1].empty() ?\
    \ std::optional{ans} : std::nullopt;\n    U longest = 0;\n    std::size_t open\
    \ = 0;\n    for (auto &side : a) {\n        std::sort(side.rbegin(), side.rend());\n\
    \        for (std::size_t i = 0; i < side.size();) {\n            const U far\
    \ = side[i].first;\n            if (far > longest) {\n                longest\
    \ = far;\n                open = ans.trips.size();\n            }\n          \
    \  ans.distance += 2 * far;\n            auto &run = ans.trips.emplace_back();\n\
    \            auto end = std::min(side.size(), i + std::size_t(capacity));\n  \
    \          while (i < end)\n                run.push_back(side[i++].second);\n\
    \            std::reverse(run.begin(), run.end());\n        }\n    }\n    if (longest)\
    \ {\n        ans.distance -= longest;\n        std::swap(ans.trips[open], ans.trips.back());\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DepotParcelPickup.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DepotParcelPickup.hpp
layout: document
title: "\u4E21\u5074\u306E\u5C4A\u3051\u5148\u3078\u5B9A\u54E1\u3064\u304D\u3067\u914D\
  \u9001\u3057\u6700\u7D42\u4FBF\u3060\u3051\u7247\u9053\u306B\u3059\u308B"
---

## 問題

原点にある荷物の届け先と1便の積載上限が与えられる。最終便を除いて原点に戻る条件で、数直線上の配送の最短総距離を求める。

## API

`depot_parcel_delivery(addresses,capacity)` は最短距離と便ごとに訪れる入力荷物番号を返す。

原点宛の荷物は運送なしで完了し trips には含めない。各便は原点から出発し、最後の便は最遠の届け先で終了する。非零の届け先があり定員0なら nullopt。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

原点をまたぐ便はそこで分けても距離が増えない。各側で遠い順に定員個ずつ組むと、各境界を越えなければならない便数の下界を全て同時に達成できる。全便を戻す距離から、最遠の1便の帰路だけを引くのが最適。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DepotParcelPickup.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{-4,-2,3};
    auto s=depot_parcel_delivery(p,2);assert(s && s->distance==10);
}
~~~
{% endraw %}
