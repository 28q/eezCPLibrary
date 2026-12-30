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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LampToggleWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampToggleWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/LampToggleWalk.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampToggleWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LampToggleWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LampToggleWalk.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Starting\
    \ at start does not touch a lamp. Every arrival at a neighbor toggles that lamp.\n\
    inline std::optional<std::vector<int>> lamp_toggle_walk(const std::vector<std::vector<int>>\
    \ &g,\n                                                        std::span<const\
    \ int> p, std::span<const int> q,\n                                          \
    \              int start, int goal,\n                                        \
    \                std::size_t budget = 5000000) {\n    using namespace transport_detail;\n\
    \    int n = size(g.size());\n    check(p.size() == g.size() && q.size() == g.size()\
    \ && start >= 0 && start < n && goal >= 0 &&\n          goal < n);\n    bits(p);\n\
    \    bits(q);\n    for (auto &x : g)\n        for (int v : x)\n            check(v\
    \ >= 0 && v < n);\n    if (n > 20)\n        throw std::length_error(\"lamp walk\
    \ vertices\");\n    int mask = 0;\n    for (int i = 0; i < n; ++i)\n        mask\
    \ |= (p[i] ^ q[i]) << i;\n    if (!mask && start == goal)\n        return std::vector<int>{start};\n\
    \    int S = (1 << n) * n;\n    if (std::size_t(S) > budget)\n        throw std::length_error(\"\
    lamp walk state budget\");\n    std::vector<int> par(S, -2), queue{start};\n \
    \   par[start] = -1;\n    int terminal = mask * n + goal;\n    for (std::size_t\
    \ i = 0; i < queue.size() && par[terminal] == -2; ++i) {\n        int s = queue[i];\n\
    \        for (int v : g[s % n]) {\n            int t = ((s / n) ^ (1 << v)) *\
    \ n + v;\n            if (par[t] == -2) {\n                par[t] = s;\n     \
    \           queue.push_back(t);\n            }\n        }\n    }\n    if (par[terminal]\
    \ == -2)\n        return std::nullopt;\n    std::vector<int> out;\n    for (int\
    \ x = terminal; x != -1; x = par[x])\n        out.push_back(x % n);\n    std::reverse(out.begin(),\
    \ out.end());\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampToggleWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LampToggleWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\n// Starting at start does not touch a lamp. Every arrival\
    \ at a neighbor toggles that lamp.\ninline std::optional<std::vector<int>> lamp_toggle_walk(const\
    \ std::vector<std::vector<int>> &g,\n                                        \
    \                std::span<const int> p, std::span<const int> q,\n           \
    \                                             int start, int goal,\n         \
    \                                               std::size_t budget = 5000000)\
    \ {\n    using namespace transport_detail;\n    int n = size(g.size());\n    check(p.size()\
    \ == g.size() && q.size() == g.size() && start >= 0 && start < n && goal >= 0\
    \ &&\n          goal < n);\n    bits(p);\n    bits(q);\n    for (auto &x : g)\n\
    \        for (int v : x)\n            check(v >= 0 && v < n);\n    if (n > 20)\n\
    \        throw std::length_error(\"lamp walk vertices\");\n    int mask = 0;\n\
    \    for (int i = 0; i < n; ++i)\n        mask |= (p[i] ^ q[i]) << i;\n    if\
    \ (!mask && start == goal)\n        return std::vector<int>{start};\n    int S\
    \ = (1 << n) * n;\n    if (std::size_t(S) > budget)\n        throw std::length_error(\"\
    lamp walk state budget\");\n    std::vector<int> par(S, -2), queue{start};\n \
    \   par[start] = -1;\n    int terminal = mask * n + goal;\n    for (std::size_t\
    \ i = 0; i < queue.size() && par[terminal] == -2; ++i) {\n        int s = queue[i];\n\
    \        for (int v : g[s % n]) {\n            int t = ((s / n) ^ (1 << v)) *\
    \ n + v;\n            if (par[t] == -2) {\n                par[t] = s;\n     \
    \           queue.push_back(t);\n            }\n        }\n    }\n    if (par[terminal]\
    \ == -2)\n        return std::nullopt;\n    std::vector<int> out;\n    for (int\
    \ x = terminal; x != -1; x = par[x])\n        out.push_back(x % n);\n    std::reverse(out.begin(),\
    \ out.end());\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LampToggleWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LampToggleWalk.hpp
layout: document
title: "\u8A2A\u554F\u9802\u70B9\u306E\u4E8C\u5024\u72B6\u614B\u3092\u53CD\u8EE2\u3059\
  \u308B\u6307\u5B9A\u6700\u7D42\u72B6\u614B\u306E\u6700\u77ED\u6709\u5411\u6B69\u9053"
---

## 問題

頂点に到着するたびそのランプだけ反転する。有向隣接リスト・初期と目標の点灯列・始終点から最短の歩行を求める。

## API

`lamp_toggle_walk(g,p,q,start,goal,budget=5000000)` は始終点を含む最短頂点列、不能なら `nullopt`を返す。

開始時には反転しない。自己ループも一手。頂点数20以下、状態予算超過は length_error。

## 計算量

N は頂点数、M は辺数。 時間 $O((N+M)2^N)$、領域 $O(N2^N)$。

## なぜ正しいか

各頂点の到着回数の偶奇と現在地だけで次の状態が定まる。これらの組に対する幅優先探索で最短になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LampToggleWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=lamp_toggle_walk({ {1},{} },std::vector<int>{0,0},std::vector<int>{0,1},0,1); assert(a && a->size()==2);
}
~~~
{% endraw %}
