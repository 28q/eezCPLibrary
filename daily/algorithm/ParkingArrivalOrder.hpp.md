---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch03.cpp
    title: tests/sequence_transport/batch03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParkingArrivalOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParkingArrivalOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParkingArrivalOrder.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParkingArrivalOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParkingArrivalOrder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ParkingArrivalOrder.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// A car takes the first empty\
    \ circular slot at or clockwise after its preferred slot.\ninline std::optional<std::vector<int>>\
    \ parking_arrival_order(std::span<const int> home,\n                         \
    \                                    std::span<const int> parked) {\n    using\
    \ namespace transport_detail;\n    const int n = size(parked.size()), m = size(home.size());\n\
    \    check(m <= n);\n    if (n > std::numeric_limits<int>::max() / 2)\n      \
    \  throw std::length_error(\"parking segment tree\");\n    std::vector<int> slot(m,\
    \ -1), empty(std::size_t(n) + 1);\n    for (int i = 0; i < m; ++i)\n        check(0\
    \ <= home[i] && home[i] < n);\n    for (int i = 0; i < n; ++i) {\n        int\
    \ id = parked[i];\n        empty[i + 1] = empty[i] + (id == -1);\n        if (id\
    \ != -1) {\n            check(0 <= id && id < m && slot[id] < 0);\n          \
    \  slot[id] = i;\n        }\n    }\n    if (std::find(slot.begin(), slot.end(),\
    \ -1) != slot.end())\n        return std::nullopt;\n    std::vector<std::vector<int>>\
    \ g(2 * n);\n    std::vector<int> deg(2 * n);\n    auto edge = [&](int x, int\
    \ y) {\n        g[x].push_back(y);\n        ++deg[y];\n    };\n    for (int i\
    \ = 1; i < n; ++i) {\n        edge(2 * i, i);\n        edge(2 * i + 1, i);\n \
    \   }\n    auto prior = [&](int l, int r, int v) {\n        if (empty[l] != empty[r])\n\
    \            return false;\n        for (l += n, r += n; l < r; l /= 2, r /= 2)\
    \ {\n            if (l & 1)\n                edge(l++, v);\n            if (r\
    \ & 1)\n                edge(--r, v);\n        }\n        return true;\n    };\n\
    \    for (int id = 0; id < m; ++id) {\n        int h = home[id], s = slot[id];\n\
    \        bool ok = h <= s ? prior(h, s, s + n) : (prior(h, n, s + n) && prior(0,\
    \ s, s + n));\n        if (!ok)\n            return std::nullopt;\n    }\n   \
    \ std::vector<int> todo, order;\n    for (int v = 1; v < 2 * n; ++v)\n       \
    \ if (!deg[v])\n            todo.push_back(v);\n    for (std::size_t i = 0; i\
    \ < todo.size(); ++i) {\n        int u = todo[i];\n        if (u >= n && parked[u\
    \ - n] != -1)\n            order.push_back(parked[u - n]);\n        for (int v\
    \ : g[u])\n            if (--deg[v] == 0)\n                todo.push_back(v);\n\
    \    }\n    if (order.size() != home.size())\n        return std::nullopt;\n \
    \   return order;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParkingArrivalOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParkingArrivalOrder.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// A car takes the first empty circular slot at or clockwise after its preferred\
    \ slot.\ninline std::optional<std::vector<int>> parking_arrival_order(std::span<const\
    \ int> home,\n                                                             std::span<const\
    \ int> parked) {\n    using namespace transport_detail;\n    const int n = size(parked.size()),\
    \ m = size(home.size());\n    check(m <= n);\n    if (n > std::numeric_limits<int>::max()\
    \ / 2)\n        throw std::length_error(\"parking segment tree\");\n    std::vector<int>\
    \ slot(m, -1), empty(std::size_t(n) + 1);\n    for (int i = 0; i < m; ++i)\n \
    \       check(0 <= home[i] && home[i] < n);\n    for (int i = 0; i < n; ++i) {\n\
    \        int id = parked[i];\n        empty[i + 1] = empty[i] + (id == -1);\n\
    \        if (id != -1) {\n            check(0 <= id && id < m && slot[id] < 0);\n\
    \            slot[id] = i;\n        }\n    }\n    if (std::find(slot.begin(),\
    \ slot.end(), -1) != slot.end())\n        return std::nullopt;\n    std::vector<std::vector<int>>\
    \ g(2 * n);\n    std::vector<int> deg(2 * n);\n    auto edge = [&](int x, int\
    \ y) {\n        g[x].push_back(y);\n        ++deg[y];\n    };\n    for (int i\
    \ = 1; i < n; ++i) {\n        edge(2 * i, i);\n        edge(2 * i + 1, i);\n \
    \   }\n    auto prior = [&](int l, int r, int v) {\n        if (empty[l] != empty[r])\n\
    \            return false;\n        for (l += n, r += n; l < r; l /= 2, r /= 2)\
    \ {\n            if (l & 1)\n                edge(l++, v);\n            if (r\
    \ & 1)\n                edge(--r, v);\n        }\n        return true;\n    };\n\
    \    for (int id = 0; id < m; ++id) {\n        int h = home[id], s = slot[id];\n\
    \        bool ok = h <= s ? prior(h, s, s + n) : (prior(h, n, s + n) && prior(0,\
    \ s, s + n));\n        if (!ok)\n            return std::nullopt;\n    }\n   \
    \ std::vector<int> todo, order;\n    for (int v = 1; v < 2 * n; ++v)\n       \
    \ if (!deg[v])\n            todo.push_back(v);\n    for (std::size_t i = 0; i\
    \ < todo.size(); ++i) {\n        int u = todo[i];\n        if (u >= n && parked[u\
    \ - n] != -1)\n            order.push_back(parked[u - n]);\n        for (int v\
    \ : g[u])\n            if (--deg[v] == 0)\n                todo.push_back(v);\n\
    \    }\n    if (order.size() != home.size())\n        return std::nullopt;\n \
    \   return order;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ParkingArrivalOrder.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParkingArrivalOrder.hpp
layout: document
title: "\u5E0C\u671B\u6DFB\u5B57\u304B\u3089\u306E\u9010\u6B21\u7A7A\u304D\u4F4D\u7F6E\
  \u5272\u5F53\u306B\u304A\u3051\u308B\u633F\u5165\u9806\u5FA9\u5143"
---

## 問題

円形の駐車場と、各車の希望枠・最終配置が与えられる。希望枠から時計回りに最初の空枠へ停める操作でその配置を作る到着順を求める。

## API

`parking_arrival_order(home,parked)` は可否・実際の入庫順を返す。

home の添字が車番号、parked は各枠の車番号（空は −1）。範囲外の値や重複車は invalid_argument。すべての車が一度ずつ停められなければ nullopt。

## 計算量

$N$ は枠数、$M$ は車の数。 時間 $O(N+M\log N)$、領域 $O(N+M\log N)$。

## なぜ正しいか

希望枠から最終枠の直前までは、その車が来る時点で全部埋まっていなければならない。最終空枠を通るなら不可能。その他は区間内の全車を先行条件とする有向辺で表し、トポロジカル順に入れれば必要十分。区間から1点への辺をセグメント木で圧縮する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParkingArrivalOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> home{0,0,1}, slots{0,2,1};
    auto s=parking_arrival_order(home,slots);assert(s && s->back()==1);
}
~~~
{% endraw %}
