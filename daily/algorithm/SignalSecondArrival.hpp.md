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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignalSecondArrival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignalSecondArrival.hpp
  bundledCode: "#line 2 \"daily/algorithm/SignalSecondArrival.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignalSecondArrival.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignalSecondArrival.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/SignalSecondArrival.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Directed adjacency accepted.\
    \ A nonempty walk may revisit either endpoint.\ninline std::optional<std::uint64_t>\
    \ signal_second_arrival(const std::vector<std::vector<int>> &g,\n            \
    \                                              int start, int goal, std::uint64_t\
    \ travel,\n                                                          std::uint64_t\
    \ phase) {\n    using namespace transport_detail;\n    int n = size(g.size());\n\
    \    check(0 <= start && start < n && 0 <= goal && goal < n && travel && phase);\n\
    \    for (auto &x : g)\n        for (int v : x)\n            check(0 <= v && v\
    \ < n);\n    std::vector<U> a(n, ~U(0)), b = a;\n    std::vector<std::pair<int,\
    \ U>> queue{{start, 0}};\n    a[start] = 0;\n    for (std::size_t i = 0; i < queue.size();\
    \ ++i) {\n        auto [u, h] = queue[i];\n        if (u == goal && h == b[u])\
    \ {\n            U t = 0;\n            for (U j = 0; j < h; ++j) {\n         \
    \       if ((t / phase) % 2)\n                    t = add(t, phase - t % phase);\n\
    \                t = add(t, travel);\n            }\n            return t;\n \
    \       }\n        for (int v : g[u]) {\n            U d = h + 1;\n          \
    \  if (d < a[v]) {\n                a[v] = d;\n                queue.emplace_back(v,\
    \ d);\n            } else if (d != a[v] && d < b[v]) {\n                b[v] =\
    \ d;\n                queue.emplace_back(v, d);\n            }\n        }\n  \
    \  }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignalSecondArrival.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignalSecondArrival.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// Directed adjacency accepted. A nonempty walk may revisit either endpoint.\n\
    inline std::optional<std::uint64_t> signal_second_arrival(const std::vector<std::vector<int>>\
    \ &g,\n                                                          int start, int\
    \ goal, std::uint64_t travel,\n                                              \
    \            std::uint64_t phase) {\n    using namespace transport_detail;\n \
    \   int n = size(g.size());\n    check(0 <= start && start < n && 0 <= goal &&\
    \ goal < n && travel && phase);\n    for (auto &x : g)\n        for (int v : x)\n\
    \            check(0 <= v && v < n);\n    std::vector<U> a(n, ~U(0)), b = a;\n\
    \    std::vector<std::pair<int, U>> queue{{start, 0}};\n    a[start] = 0;\n  \
    \  for (std::size_t i = 0; i < queue.size(); ++i) {\n        auto [u, h] = queue[i];\n\
    \        if (u == goal && h == b[u]) {\n            U t = 0;\n            for\
    \ (U j = 0; j < h; ++j) {\n                if ((t / phase) % 2)\n            \
    \        t = add(t, phase - t % phase);\n                t = add(t, travel);\n\
    \            }\n            return t;\n        }\n        for (int v : g[u]) {\n\
    \            U d = h + 1;\n            if (d < a[v]) {\n                a[v] =\
    \ d;\n                queue.emplace_back(v, d);\n            } else if (d != a[v]\
    \ && d < b[v]) {\n                b[v] = d;\n                queue.emplace_back(v,\
    \ d);\n            }\n        }\n    }\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SignalSecondArrival.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignalSecondArrival.hpp
layout: document
title: "\u5468\u671F\u7684\u306A\u5168\u9802\u70B9\u306E\u51FA\u767A\u53EF\u5426\u5236\
  \u7D04\u4ED8\u304D\u7B2C\u4E8C\u6700\u65E9\u5230\u7740\u6642\u523B"
---

## 問題

全道路が同一所要時間で全交差点が同周期で赤青を切り替える。有向道路網の始終点から2番目に小さい異なる到着時刻を求める。

## API

`signal_second_arrival(g,start,goal,travel,phase)` は2番目の時刻、存在しなければ `nullopt`を返す。

時刻0で青、青・赤各 phase。青なら即座に出る。再訪可。始終点一致時は0手も数える。64ビットを超えれば overflow_error。

## 計算量

N は頂点数、M は辺数。 時間 $O(N+M)$、領域 $O(N)$。

## なぜ正しいか

同手数は同時刻になり、手数に対して時刻は厳密増加する。各頂点で異なる2手数だけを幅優先順に保持し、2番目の手数に対し信号をシミュレートする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignalSecondArrival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=signal_second_arrival({ {1},{0} },0,1,2,3); assert(v && *v==8);
}
~~~
{% endraw %}
