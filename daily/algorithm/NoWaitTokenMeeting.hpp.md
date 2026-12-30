---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitTokenMeeting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitTokenMeeting.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoWaitTokenMeeting.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitTokenMeeting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitTokenMeeting.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/NoWaitTokenMeeting.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\nstruct NoWaitMeeting\
    \ {\n    int rounds, vertex;\n};\n// Every marked walker MUST traverse an edge\
    \ each tick; sharing vertices/edges is allowed.\ninline std::optional<NoWaitMeeting>\n\
    no_wait_token_meeting(int n, std::span<const std::pair<int, int>> edges, std::span<const\
    \ int> starts) {\n    using namespace transport_detail;\n    check(n > 0);\n \
    \   auto valid = [n](int x) { return x >= 0 && x < n; };\n    if (n > std::numeric_limits<int>::max()\
    \ / 2)\n        throw std::length_error(\"parity layer size\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u, v] : edges) {\n        check(valid(u) && valid(v));\n\
    \        adj[u].push_back(v);\n        adj[v].push_back(u);\n    }\n    std::vector<int>\
    \ distinct;\n    std::vector<bool> seen(n);\n    for (int v : starts) {\n    \
    \    check(valid(v));\n        if (!seen[v]) {\n            seen[v] = true;\n\
    \            distinct.push_back(v);\n        }\n    }\n    if (distinct.empty())\n\
    \        return NoWaitMeeting{0, 0};\n    if (distinct.size() == 1)\n        return\
    \ NoWaitMeeting{0, distinct[0]};\n    std::vector<int> worst(2 * n);\n    int\
    \ inf = std::numeric_limits<int>::max();\n    for (int s : distinct) {\n     \
    \   if (adj[s].empty())\n            return std::nullopt;\n        std::vector<int>\
    \ dist(2 * n, inf), queue{2 * s};\n        dist[2 * s] = 0;\n        for (std::size_t\
    \ i = 0; i < queue.size(); ++i) {\n            int z = queue[i];\n           \
    \ for (int v : adj[z / 2]) {\n                int w = 2 * v + (1 - z % 2);\n \
    \               if (dist[w] == inf) {\n                    dist[w] = dist[z] +\
    \ 1;\n                    queue.push_back(w);\n                }\n           \
    \ }\n        }\n        for (int i = 0; i < 2 * n; ++i)\n            worst[i]\
    \ = std::max(worst[i], dist[i]);\n    }\n    int z = int(std::min_element(worst.begin(),\
    \ worst.end()) - worst.begin());\n    if (worst[z] == inf)\n        return std::nullopt;\n\
    \    return NoWaitMeeting{worst[z], z / 2};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoWaitTokenMeeting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoWaitTokenMeeting.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\nstruct NoWaitMeeting {\n    int rounds, vertex;\n};\n\
    // Every marked walker MUST traverse an edge each tick; sharing vertices/edges\
    \ is allowed.\ninline std::optional<NoWaitMeeting>\nno_wait_token_meeting(int\
    \ n, std::span<const std::pair<int, int>> edges, std::span<const int> starts)\
    \ {\n    using namespace transport_detail;\n    check(n > 0);\n    auto valid\
    \ = [n](int x) { return x >= 0 && x < n; };\n    if (n > std::numeric_limits<int>::max()\
    \ / 2)\n        throw std::length_error(\"parity layer size\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u, v] : edges) {\n        check(valid(u) && valid(v));\n\
    \        adj[u].push_back(v);\n        adj[v].push_back(u);\n    }\n    std::vector<int>\
    \ distinct;\n    std::vector<bool> seen(n);\n    for (int v : starts) {\n    \
    \    check(valid(v));\n        if (!seen[v]) {\n            seen[v] = true;\n\
    \            distinct.push_back(v);\n        }\n    }\n    if (distinct.empty())\n\
    \        return NoWaitMeeting{0, 0};\n    if (distinct.size() == 1)\n        return\
    \ NoWaitMeeting{0, distinct[0]};\n    std::vector<int> worst(2 * n);\n    int\
    \ inf = std::numeric_limits<int>::max();\n    for (int s : distinct) {\n     \
    \   if (adj[s].empty())\n            return std::nullopt;\n        std::vector<int>\
    \ dist(2 * n, inf), queue{2 * s};\n        dist[2 * s] = 0;\n        for (std::size_t\
    \ i = 0; i < queue.size(); ++i) {\n            int z = queue[i];\n           \
    \ for (int v : adj[z / 2]) {\n                int w = 2 * v + (1 - z % 2);\n \
    \               if (dist[w] == inf) {\n                    dist[w] = dist[z] +\
    \ 1;\n                    queue.push_back(w);\n                }\n           \
    \ }\n        }\n        for (int i = 0; i < 2 * n; ++i)\n            worst[i]\
    \ = std::max(worst[i], dist[i]);\n    }\n    int z = int(std::min_element(worst.begin(),\
    \ worst.end()) - worst.begin());\n    if (worst[z] == inf)\n        return std::nullopt;\n\
    \    return NoWaitMeeting{worst[z], z / 2};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoWaitTokenMeeting.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoWaitTokenMeeting.hpp
layout: document
title: "\u5F85\u6A5F\u4E0D\u53EF\u306E\u8907\u6570\u70B9\u306E\u540C\u6642\u5408\u6D41\
  \u6700\u65E9\u6642\u523B\u3068\u5408\u6D41\u9802\u70B9"
---

## 問題


無向グラフと複数の出発頂点が与えられる。各点は各整数時刻に必ず一辺を移動する。 全点が同時に同一頂点に到着できる最早時刻と頂点を返す。不可能なら解なし。

## API

`no_wait_token_meeting(n,edges,starts)` は最短の同時合流時刻・頂点、または不可能を返す。

同じ辺・頂点の共有は許す。自己辺は1歩の待機として機能する。全部同じ始点なら0、駒なしなら時刻0と頂点0。グラフは1頂点以上。

## 計算量

$N,M$ は頂点・辺数、$A$ は駒数、$S$ は異なる出発頂点数。 時間 $O(N+M+A+S(N+M))$、領域 $O(N+M)$。

## なぜ正しいか

同じ頂点へ到達する歩数を偶奇別にBFSする。辺を往復すれば同じ偶奇のまま2歩ずつ延長できるので、全員がその偶奇で到達できる最初の共通時刻は各最短距離の最大。孤立始点が他の場所の駒と合流できない場合を別扱いする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoWaitTokenMeeting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{ {0,1},{1,2}};std::vector<int> starts{0,2};
    auto s=no_wait_token_meeting(3,e,starts);assert(s && s->vertex==1 && s->rounds==1);
}
~~~
{% endraw %}
