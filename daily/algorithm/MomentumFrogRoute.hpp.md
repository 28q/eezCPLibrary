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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MomentumFrogRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MomentumFrogRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/MomentumFrogRoute.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MomentumFrogRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MomentumFrogRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/MomentumFrogRoute.hpp\"\
    \n#include <map>\n#include <optional>\nnamespace eez::daily {\n// First jump is\
    \ 1; each next jump is previous distance + (-1,0,1) and remains positive.\ninline\
    \ std::optional<std::vector<int>> momentum_frog_route(std::span<const std::int32_t>\
    \ stones) {\n    using namespace transport_detail;\n    int n = size(stones.size());\n\
    \    check(n > 0 && stones[0] == 0);\n    std::map<std::int64_t, int> index;\n\
    \    for (int i = 0; i < n; ++i) {\n        check(i == 0 || stones[i - 1] < stones[i]);\n\
    \        index.emplace(stones[i], i);\n    }\n    if (n == 1)\n        return\
    \ std::vector<int>{0};\n    struct State {\n        int pos, step, prev;\n   \
    \ };\n    std::vector<State> queue{{0, 0, -1}};\n    std::vector<std::map<int,\
    \ int>> seen(n);\n    for (std::size_t i = 0; i < queue.size(); ++i) {\n     \
    \   auto s = queue[i];\n        if (s.pos == n - 1) {\n            std::vector<int>\
    \ ans;\n            for (int j = size(i); j != -1; j = queue[j].prev)\n      \
    \          ans.push_back(queue[j].pos);\n            std::reverse(ans.begin(),\
    \ ans.end());\n            return ans;\n        }\n        for (int delta = -1;\
    \ delta <= 1; ++delta) {\n            auto k = std::int64_t(s.step) + delta;\n\
    \            if (k <= 0)\n                continue;\n            auto it = index.find(std::int64_t(stones[s.pos])\
    \ + k);\n            if (it == index.end())\n                continue;\n     \
    \       if (seen[it->second].emplace(static_cast<int>(k), 0).second)\n       \
    \         queue.push_back({it->second, static_cast<int>(k), size(i)});\n     \
    \   }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MomentumFrogRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MomentumFrogRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <optional>\nnamespace\
    \ eez::daily {\n// First jump is 1; each next jump is previous distance + (-1,0,1)\
    \ and remains positive.\ninline std::optional<std::vector<int>> momentum_frog_route(std::span<const\
    \ std::int32_t> stones) {\n    using namespace transport_detail;\n    int n =\
    \ size(stones.size());\n    check(n > 0 && stones[0] == 0);\n    std::map<std::int64_t,\
    \ int> index;\n    for (int i = 0; i < n; ++i) {\n        check(i == 0 || stones[i\
    \ - 1] < stones[i]);\n        index.emplace(stones[i], i);\n    }\n    if (n ==\
    \ 1)\n        return std::vector<int>{0};\n    struct State {\n        int pos,\
    \ step, prev;\n    };\n    std::vector<State> queue{{0, 0, -1}};\n    std::vector<std::map<int,\
    \ int>> seen(n);\n    for (std::size_t i = 0; i < queue.size(); ++i) {\n     \
    \   auto s = queue[i];\n        if (s.pos == n - 1) {\n            std::vector<int>\
    \ ans;\n            for (int j = size(i); j != -1; j = queue[j].prev)\n      \
    \          ans.push_back(queue[j].pos);\n            std::reverse(ans.begin(),\
    \ ans.end());\n            return ans;\n        }\n        for (int delta = -1;\
    \ delta <= 1; ++delta) {\n            auto k = std::int64_t(s.step) + delta;\n\
    \            if (k <= 0)\n                continue;\n            auto it = index.find(std::int64_t(stones[s.pos])\
    \ + k);\n            if (it == index.end())\n                continue;\n     \
    \       if (seen[it->second].emplace(static_cast<int>(k), 0).second)\n       \
    \         queue.push_back({it->second, static_cast<int>(k), size(i)});\n     \
    \   }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MomentumFrogRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MomentumFrogRoute.hpp
layout: document
title: "\u524D\u56DE\u8DF3\u8E8D\u8DDD\u96E2\xB11\u306E\u9077\u79FB\u5236\u7D04\u4ED8\
  \u304D\u4E00\u6B21\u5143\u70B9\u9593\u5230\u9054"
---

## 問題

0から始まる整列済みの石の座標が与えられる。最初は1、以後は前回の距離から高々1変えて右へ跳ぶとき、最後の石への最少手順を求める。

## API

`momentum_frog_route(stones)` は最少跳躍回数の石番号列、または不可能を返す。

石は int32_t 座標の狭義昇順列。戻り値は始点と終点を含む入力添字列。1つだけなら {0}。空列・0以外の始点・重複座標は invalid_argument。

## 計算量

$N$ は石数、$S$ は実際に訪れる（石・直前距離）の状態数。最悪 $S=O(N^2)$。 時間 $O((N+S)\log N)$、領域 $O(N+S)$。

## なぜ正しいか

次の候補は現在の石と直前の距離だけで決まり、高々3個。右向きに着地できる状態を幅優先探索し、初めて終点に着いた手順を親から復元する。到達しない石と速度を直積で確保しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MomentumFrogRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{0,1,3,5,8};
    auto s=momentum_frog_route(p);assert(s && s->size()==5);
}
~~~
{% endraw %}
