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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWaypointLeaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWaypointLeaps.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalWaypointLeaps.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWaypointLeaps.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWaypointLeaps.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/IntervalWaypointLeaps.hpp\"\
    \n#include <utility>\nnamespace eez::daily {\nstruct IntervalLeapPlan {\n    std::int64_t\
    \ step;\n    std::vector<std::int64_t> positions;\n};\ninline IntervalLeapPlan\
    \ interval_waypoint_leaps(int start,\n                                       \
    \         std::span<const std::pair<int, int>> windows) {\n    using I = std::int64_t;\n\
    \    for (auto [a, b] : windows)\n        transport_detail::check(a <= b);\n \
    \   auto run = [&](I k, std::vector<std::pair<I, I>> *hist) {\n        I a = start,\
    \ b = start;\n        for (auto [l, r] : windows) {\n            a = std::max<I>(l,\
    \ a - k);\n            b = std::min<I>(r, b + k);\n            if (a > b)\n  \
    \              return false;\n            if (hist)\n                hist->emplace_back(a,\
    \ b);\n        }\n        return true;\n    };\n    I lo = -1, hi = I(std::numeric_limits<int>::max())\
    \ - std::numeric_limits<int>::min();\n    while (hi - lo > 1) {\n        I m =\
    \ (lo + hi) / 2;\n        if (run(m, nullptr))\n            hi = m;\n        else\n\
    \            lo = m;\n    }\n    std::vector<std::pair<I, I>> hist;\n    run(hi,\
    \ &hist);\n    std::vector<I> x(hist.size());\n    for (std::size_t i = hist.size();\
    \ i-- > 0;)\n        x[i] = i + 1 == x.size() ? hist[i].first : std::clamp(x[i\
    \ + 1], hist[i].first, hist[i].second);\n    return {hi, std::move(x)};\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalWaypointLeaps.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalWaypointLeaps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\nnamespace eez::daily\
    \ {\nstruct IntervalLeapPlan {\n    std::int64_t step;\n    std::vector<std::int64_t>\
    \ positions;\n};\ninline IntervalLeapPlan interval_waypoint_leaps(int start,\n\
    \                                                std::span<const std::pair<int,\
    \ int>> windows) {\n    using I = std::int64_t;\n    for (auto [a, b] : windows)\n\
    \        transport_detail::check(a <= b);\n    auto run = [&](I k, std::vector<std::pair<I,\
    \ I>> *hist) {\n        I a = start, b = start;\n        for (auto [l, r] : windows)\
    \ {\n            a = std::max<I>(l, a - k);\n            b = std::min<I>(r, b\
    \ + k);\n            if (a > b)\n                return false;\n            if\
    \ (hist)\n                hist->emplace_back(a, b);\n        }\n        return\
    \ true;\n    };\n    I lo = -1, hi = I(std::numeric_limits<int>::max()) - std::numeric_limits<int>::min();\n\
    \    while (hi - lo > 1) {\n        I m = (lo + hi) / 2;\n        if (run(m, nullptr))\n\
    \            hi = m;\n        else\n            lo = m;\n    }\n    std::vector<std::pair<I,\
    \ I>> hist;\n    run(hi, &hist);\n    std::vector<I> x(hist.size());\n    for\
    \ (std::size_t i = hist.size(); i-- > 0;)\n        x[i] = i + 1 == x.size() ?\
    \ hist[i].first : std::clamp(x[i + 1], hist[i].first, hist[i].second);\n    return\
    \ {hi, std::move(x)};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IntervalWaypointLeaps.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalWaypointLeaps.hpp
layout: document
title: "\u533A\u9593\u5217\u306E\u9806\u6B21\u8A2A\u554F\u306B\u304A\u3051\u308B\u6700\
  \u5927\u79FB\u52D5\u8DDD\u96E2\u306E\u6700\u5C0F\u5316"
---

## 問題

整数の出発位置と閉区間列に対し各区間から1点ずつ順番に訪れる。1回当たりの移動幅の最大値を最小化する。

## API

`interval_waypoint_leaps(start,windows)` は最小の最大幅 step と訪問位置 positionsを返す。

座標は int、距離は64ビット。区間順は固定。

## 計算量

N は区間数、U は int 座標域の幅。 時間 $O(N\log U)$、領域 $O(N)$。

## なぜ正しいか

幅を固定すると次の到達集合は、前の到達区間を両側へその幅だけ広げて次の区間と交差したもの。可否は単調で、最適幅で後ろから代表点を復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalWaypointLeaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=interval_waypoint_leaps(0,std::vector<std::pair<int,int>>{ {2,3},{6,8} }); assert(r.step==3);
}
~~~
{% endraw %}
