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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FlightCouponItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlightCouponItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/FlightCouponItinerary.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlightCouponItinerary.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FlightCouponItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/FlightCouponItinerary.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Smallest\
    \ lexicographic vertex itinerary that consumes every directed coupon exactly once.\n\
    inline std::optional<std::vector<int>>\nflight_coupon_itinerary(int n, int start,\
    \ std::span<const std::pair<int, int>> flights) {\n    using namespace transport_detail;\n\
    \    check(n > 0 && start >= 0 && start < n);\n    int m = size(flights.size());\n\
    \    std::vector<std::vector<int>> g(n);\n    std::vector<std::int64_t> d(n);\n\
    \    for (auto [u, v] : flights) {\n        check(u >= 0 && u < n && v >= 0 &&\
    \ v < n);\n        g[u].push_back(v);\n        ++d[u];\n        --d[v];\n    }\n\
    \    int ends = 0;\n    for (int i = 0; i < n; ++i) {\n        if (d[i] == -1)\n\
    \            ++ends;\n        else if (d[i] != 0 && (i != start || d[i] != 1))\n\
    \            return std::nullopt;\n    }\n    if (ends > 1)\n        return std::nullopt;\n\
    \    for (auto &v : g)\n        std::sort(v.rbegin(), v.rend());\n    std::vector<int>\
    \ stack{start}, ans;\n    while (!stack.empty()) {\n        int v = stack.back();\n\
    \        if (g[v].empty()) {\n            ans.push_back(v);\n            stack.pop_back();\n\
    \        } else {\n            int u = g[v].back();\n            g[v].pop_back();\n\
    \            stack.push_back(u);\n        }\n    }\n    if (ans.size() != std::size_t(m)\
    \ + 1)\n        return std::nullopt;\n    std::reverse(ans.begin(), ans.end());\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlightCouponItinerary.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FlightCouponItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\n// Smallest lexicographic vertex itinerary that consumes\
    \ every directed coupon exactly once.\ninline std::optional<std::vector<int>>\n\
    flight_coupon_itinerary(int n, int start, std::span<const std::pair<int, int>>\
    \ flights) {\n    using namespace transport_detail;\n    check(n > 0 && start\
    \ >= 0 && start < n);\n    int m = size(flights.size());\n    std::vector<std::vector<int>>\
    \ g(n);\n    std::vector<std::int64_t> d(n);\n    for (auto [u, v] : flights)\
    \ {\n        check(u >= 0 && u < n && v >= 0 && v < n);\n        g[u].push_back(v);\n\
    \        ++d[u];\n        --d[v];\n    }\n    int ends = 0;\n    for (int i =\
    \ 0; i < n; ++i) {\n        if (d[i] == -1)\n            ++ends;\n        else\
    \ if (d[i] != 0 && (i != start || d[i] != 1))\n            return std::nullopt;\n\
    \    }\n    if (ends > 1)\n        return std::nullopt;\n    for (auto &v : g)\n\
    \        std::sort(v.rbegin(), v.rend());\n    std::vector<int> stack{start},\
    \ ans;\n    while (!stack.empty()) {\n        int v = stack.back();\n        if\
    \ (g[v].empty()) {\n            ans.push_back(v);\n            stack.pop_back();\n\
    \        } else {\n            int u = g[v].back();\n            g[v].pop_back();\n\
    \            stack.push_back(u);\n        }\n    }\n    if (ans.size() != std::size_t(m)\
    \ + 1)\n        return std::nullopt;\n    std::reverse(ans.begin(), ans.end());\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FlightCouponItinerary.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FlightCouponItinerary.hpp
layout: document
title: "\u822A\u7A7A\u5238\u3092\u4F7F\u3044\u5207\u308B\u8F9E\u66F8\u9806\u6700\u5C0F\
  \u306E\u65C5\u7A0B"
---

## 問題

出発都市と一度ずつ使う有向航空券の多重集合から、全券を使い切る都市列のうち辞書順最小のものを求める。

## API

`flight_coupon_itinerary(n,start,flights)` は都市列、不能なら `nullopt`を返す。

都市の大小は整数の通常順。同一券が複数あってよく、帰着先は任意。

## 計算量

N は都市数、M は券数。 時間 $O(N+M\log M)$、領域 $O(N+M)$。

## なぜ正しいか

出入次数を満たすとき、辞書順に辺を取り出す Hierholzer 法の帰りがけで逆順に確定する。残りを辿れない枝は帰りがけで末尾に回り、残りを完遂できる最小行先が先頭になる。未使用券が残れば不可能。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FlightCouponItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=flight_coupon_itinerary(3,0,std::vector<std::pair<int,int>>{ {0,1},{0,2},{2,0} }); assert(p && (*p)[1]==2);
}
~~~
{% endraw %}
