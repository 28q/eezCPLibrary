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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PricedRoadFuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedRoadFuel.hpp
  bundledCode: "#line 2 \"daily/algorithm/PricedRoadFuel.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedRoadFuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedRoadFuel.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/PricedRoadFuel.hpp\"\
    \n#include <optional>\n#include <tuple>\nnamespace eez::daily {\nstruct RoadFuelBuy\
    \ {\n    std::uint64_t cost;\n    std::vector<std::pair<int, std::uint32_t>> at_station;\n\
    };\n// Buy any nonnegative amount at given unit prices, subject to a tank cap\
    \ and 1 fuel per road unit.\ninline std::optional<RoadFuelBuy>\npriced_road_fuel(std::uint32_t\
    \ goal, std::uint32_t cap, std::uint32_t initial,\n                 std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> stations) {\n    using namespace transport_detail;\n\
    \    check(initial <= cap);\n    int n = size(stations.size());\n    using S =\
    \ std::tuple<std::uint32_t, std::uint32_t, int>;\n    std::vector<S> all, s;\n\
    \    for (int i = 0; i < n; ++i) {\n        auto [x, c] = stations[i];\n     \
    \   check(x <= goal);\n        if (x < goal)\n            all.emplace_back(x,\
    \ c, i);\n    }\n    std::sort(all.begin(), all.end());\n    for (auto row : all)\n\
    \        if (s.empty() || std::get<0>(s.back()) != std::get<0>(row))\n       \
    \     s.push_back(row);\n    s.emplace_back(goal, 0, -1);\n    if (std::get<0>(s[0])\
    \ > initial)\n        return std::nullopt;\n    std::uint32_t fuel = initial -\
    \ std::get<0>(s[0]);\n    std::vector<std::size_t> next(s.size()), stack{s.size()\
    \ - 1};\n    for (std::size_t i = s.size() - 1; i--;) {\n        while (std::get<1>(s[stack.back()])\
    \ > std::get<1>(s[i]))\n            stack.pop_back();\n        next[i] = stack.back();\n\
    \        stack.push_back(i);\n    }\n    RoadFuelBuy ans{0, {}};\n    for (std::size_t\
    \ i = 0; i + 1 < s.size(); ++i) {\n        auto [x, c, id] = s[i];\n        auto\
    \ gap = std::get<0>(s[i + 1]) - x;\n        if (gap > cap)\n            return\
    \ std::nullopt;\n        auto target = std::min(cap, std::get<0>(s[next[i]]) -\
    \ x);\n        if (fuel < target) {\n            auto buy = target - fuel;\n \
    \           ans.cost += U(buy) * c;\n            ans.at_station.emplace_back(id,\
    \ buy);\n            fuel = target;\n        }\n        fuel -= gap;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedRoadFuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedRoadFuel.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <tuple>\n\
    namespace eez::daily {\nstruct RoadFuelBuy {\n    std::uint64_t cost;\n    std::vector<std::pair<int,\
    \ std::uint32_t>> at_station;\n};\n// Buy any nonnegative amount at given unit\
    \ prices, subject to a tank cap and 1 fuel per road unit.\ninline std::optional<RoadFuelBuy>\n\
    priced_road_fuel(std::uint32_t goal, std::uint32_t cap, std::uint32_t initial,\n\
    \                 std::span<const std::pair<std::uint32_t, std::uint32_t>> stations)\
    \ {\n    using namespace transport_detail;\n    check(initial <= cap);\n    int\
    \ n = size(stations.size());\n    using S = std::tuple<std::uint32_t, std::uint32_t,\
    \ int>;\n    std::vector<S> all, s;\n    for (int i = 0; i < n; ++i) {\n     \
    \   auto [x, c] = stations[i];\n        check(x <= goal);\n        if (x < goal)\n\
    \            all.emplace_back(x, c, i);\n    }\n    std::sort(all.begin(), all.end());\n\
    \    for (auto row : all)\n        if (s.empty() || std::get<0>(s.back()) != std::get<0>(row))\n\
    \            s.push_back(row);\n    s.emplace_back(goal, 0, -1);\n    if (std::get<0>(s[0])\
    \ > initial)\n        return std::nullopt;\n    std::uint32_t fuel = initial -\
    \ std::get<0>(s[0]);\n    std::vector<std::size_t> next(s.size()), stack{s.size()\
    \ - 1};\n    for (std::size_t i = s.size() - 1; i--;) {\n        while (std::get<1>(s[stack.back()])\
    \ > std::get<1>(s[i]))\n            stack.pop_back();\n        next[i] = stack.back();\n\
    \        stack.push_back(i);\n    }\n    RoadFuelBuy ans{0, {}};\n    for (std::size_t\
    \ i = 0; i + 1 < s.size(); ++i) {\n        auto [x, c, id] = s[i];\n        auto\
    \ gap = std::get<0>(s[i + 1]) - x;\n        if (gap > cap)\n            return\
    \ std::nullopt;\n        auto target = std::min(cap, std::get<0>(s[next[i]]) -\
    \ x);\n        if (fuel < target) {\n            auto buy = target - fuel;\n \
    \           ans.cost += U(buy) * c;\n            ans.at_station.emplace_back(id,\
    \ buy);\n            fuel = target;\n        }\n        fuel -= gap;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PricedRoadFuel.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PricedRoadFuel.hpp
layout: document
title: "\u9053\u6CBF\u3044\u3067\u5B89\u3044\u7D66\u6CB9\u6240\u3092\u9078\u3073\u5BB9\
  \u91CF\u5185\u3067\u5168\u884C\u7A0B\u3092\u8D70\u308B"
---

## 問題

道路上の給油所位置・単価、タンク容量、初期燃料と終点が与えられる。距離1につき1消費し、各駅で任意量を購入して目的地へ着く最小費用を求める。

## API

`priced_road_fuel(goal,cap,initial,stations)` は最小費用・各購入駅と購入量を返す。

各位置、価格、購入量は uint32_t。初期燃料は容量以下。同じ位置の複数駅では最安を使う。到達不能なら nullopt。購入回数ではなく合計金額を最小化する。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

先の同額以下の駅へ届くなら、今はその駅までの分だけ用意するのが十分。届く範囲に安い駅がなければ、容量または残り行程まで満たして先の高い購入を置き換えられる。次に同額以下の駅は単調スタックでまとめて求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PricedRoadFuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> s{std::pair{0u,5u},std::pair{3u,1u}};
    auto p=priced_road_fuel(7,5,0,s);assert(p && p->cost==19);
}
~~~
{% endraw %}
