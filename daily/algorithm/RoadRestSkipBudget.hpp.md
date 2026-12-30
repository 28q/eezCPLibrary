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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRestSkipBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRestSkipBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoadRestSkipBudget.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRestSkipBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRestSkipBudget.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/RoadRestSkipBudget.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// After each leg except the last,\
    \ departures occur on a tick multiple of period unless that rest is\n// skipped.\n\
    inline std::optional<int> road_rest_skip_budget(std::span<const std::uint32_t>\
    \ travel_ticks,\n                                                std::uint32_t\
    \ period, std::uint64_t deadline_ticks) {\n    using namespace transport_detail;\n\
    \    check(period > 0);\n    int n = size(travel_ticks.size());\n    if (!n)\n\
    \        return 0;\n    const U inf = std::numeric_limits<U>::max();\n    std::vector<U>\
    \ cur(n, inf), next(n, inf);\n    cur[0] = 0;\n    for (int j = 0; j < n; ++j)\
    \ {\n        std::fill(next.begin(), next.end(), inf);\n        for (int k = 0;\
    \ k <= j; ++k)\n            if (cur[k] != inf) {\n                U t = cur[k]\
    \ + travel_ticks[j];\n                if (j + 1 < n) {\n                    next[k\
    \ + 1] = std::min(next[k + 1], t);\n                    auto rem = t % period;\n\
    \                    if (rem)\n                        t += period - rem;\n  \
    \              }\n                next[k] = std::min(next[k], t);\n          \
    \  }\n        cur.swap(next);\n    }\n    for (int k = 0; k < n; ++k)\n      \
    \  if (cur[k] <= deadline_ticks)\n            return k;\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRestSkipBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRestSkipBudget.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// After each leg except the last, departures occur on a tick multiple of\
    \ period unless that rest is\n// skipped.\ninline std::optional<int> road_rest_skip_budget(std::span<const\
    \ std::uint32_t> travel_ticks,\n                                             \
    \   std::uint32_t period, std::uint64_t deadline_ticks) {\n    using namespace\
    \ transport_detail;\n    check(period > 0);\n    int n = size(travel_ticks.size());\n\
    \    if (!n)\n        return 0;\n    const U inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> cur(n, inf), next(n, inf);\n    cur[0] = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n        std::fill(next.begin(), next.end(), inf);\n  \
    \      for (int k = 0; k <= j; ++k)\n            if (cur[k] != inf) {\n      \
    \          U t = cur[k] + travel_ticks[j];\n                if (j + 1 < n) {\n\
    \                    next[k + 1] = std::min(next[k + 1], t);\n               \
    \     auto rem = t % period;\n                    if (rem)\n                 \
    \       t += period - rem;\n                }\n                next[k] = std::min(next[k],\
    \ t);\n            }\n        cur.swap(next);\n    }\n    for (int k = 0; k <\
    \ n; ++k)\n        if (cur[k] <= deadline_ticks)\n            return k;\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoadRestSkipBudget.hpp
  requiredBy:
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoadRestSkipBudget.hpp
layout: document
title: "\u5230\u7740\u6642\u523B\u306E\u5207\u308A\u4E0A\u3052\u3092\u7701\u7565\u3057\
  \u3066\u7DE0\u5207\u5185\u306B\u5230\u9054\u3059\u308B\u6700\u5C11\u7701\u7565\u56DE\
  \u6570"
---

## 問題

順に走る各区間の所要tickと時刻目盛が与えられる。中間到着では原則として次の目盛まで待つ。締切に間に合うために待機を省く最少回数を求める。

## API

`road_rest_skip_budget(travel_ticks,period,deadline_ticks)` は最少の休憩省略回数、または不可能を返す。

period は正。到着時刻が既に目盛ぴったりなら待ちは0。最終到着には待機がない。分速や距離を整数のtickに換算して使え、浮動小数点誤差がない。

## 計算量

N は入力要素数。 時間 $O(N^2)$、領域 $O(N)$。

## なぜ正しいか

先頭からの区間数と省略数を固定した最速到着時刻を持つ。通常の遷移では次の period 倍数へ切り上げ、省略ならそのまま通過する。遅い時刻の状態が有利になることはないので各状態1値で十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadRestSkipBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{1,3,2};assert(road_rest_skip_budget(t,4,8)==1);
}
~~~
{% endraw %}
