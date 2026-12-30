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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoJugTransfer.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoJugTransfer.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoJugTransfer.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoJugTransfer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoJugTransfer.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TwoJugTransfer.hpp\"\
    \n#include <optional>\n#include <map>\n#include <utility>\n#include <array>\n\
    namespace eez::daily {\nenum class JugMove { fill_a, fill_b, empty_a, empty_b,\
    \ pour_a_b, pour_b_a };\n// Fill/empty one jug or pour until its source empties\
    \ or the recipient fills.\ninline std::optional<std::vector<JugMove>>\ntwo_jug_transfer(std::pair<std::uint32_t,\
    \ std::uint32_t> capacity,\n                 std::pair<std::uint32_t, std::uint32_t>\
    \ from,\n                 std::pair<std::uint32_t, std::uint32_t> to, std::size_t\
    \ max_states = 200000) {\n    using namespace transport_detail;\n    using P =\
    \ decltype(from);\n    auto [a, b] = capacity;\n    check(from.first <= a && from.second\
    \ <= b && to.first <= a && to.second <= b && max_states > 0);\n    struct Node\
    \ {\n        P water;\n        std::size_t prev;\n        JugMove how;\n    };\n\
    \    std::vector<Node> queue{{from, 0, JugMove::fill_a}};\n    std::map<P, std::size_t>\
    \ seen{{from, 0}};\n    for (std::size_t i = 0; i < queue.size(); ++i) {\n   \
    \     auto [x, y] = queue[i].water;\n        if (queue[i].water == to) {\n   \
    \         std::vector<JugMove> ans;\n            for (auto j = i; j; j = queue[j].prev)\n\
    \                ans.push_back(queue[j].how);\n            std::reverse(ans.begin(),\
    \ ans.end());\n            return ans;\n        }\n        auto ab = std::min(x,\
    \ b - y), ba = std::min(y, a - x);\n        std::array<P, 6> moves{P{a, y}, P{x,\
    \ b},           P{0, y},\n                               P{x, 0}, P{x - ab, y\
    \ + ab}, P{x + ba, y - ba}};\n        for (int h = 0; h < 6; ++h)\n          \
    \  if (!seen.count(moves[h])) {\n                if (queue.size() == max_states)\n\
    \                    throw std::length_error(\"jug transfer state budget\");\n\
    \                seen.emplace(moves[h], queue.size());\n                queue.push_back({moves[h],\
    \ i, static_cast<JugMove>(h)});\n            }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoJugTransfer.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoJugTransfer.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <map>\n#include\
    \ <utility>\n#include <array>\nnamespace eez::daily {\nenum class JugMove { fill_a,\
    \ fill_b, empty_a, empty_b, pour_a_b, pour_b_a };\n// Fill/empty one jug or pour\
    \ until its source empties or the recipient fills.\ninline std::optional<std::vector<JugMove>>\n\
    two_jug_transfer(std::pair<std::uint32_t, std::uint32_t> capacity,\n         \
    \        std::pair<std::uint32_t, std::uint32_t> from,\n                 std::pair<std::uint32_t,\
    \ std::uint32_t> to, std::size_t max_states = 200000) {\n    using namespace transport_detail;\n\
    \    using P = decltype(from);\n    auto [a, b] = capacity;\n    check(from.first\
    \ <= a && from.second <= b && to.first <= a && to.second <= b && max_states >\
    \ 0);\n    struct Node {\n        P water;\n        std::size_t prev;\n      \
    \  JugMove how;\n    };\n    std::vector<Node> queue{{from, 0, JugMove::fill_a}};\n\
    \    std::map<P, std::size_t> seen{{from, 0}};\n    for (std::size_t i = 0; i\
    \ < queue.size(); ++i) {\n        auto [x, y] = queue[i].water;\n        if (queue[i].water\
    \ == to) {\n            std::vector<JugMove> ans;\n            for (auto j = i;\
    \ j; j = queue[j].prev)\n                ans.push_back(queue[j].how);\n      \
    \      std::reverse(ans.begin(), ans.end());\n            return ans;\n      \
    \  }\n        auto ab = std::min(x, b - y), ba = std::min(y, a - x);\n       \
    \ std::array<P, 6> moves{P{a, y}, P{x, b},           P{0, y},\n              \
    \                 P{x, 0}, P{x - ab, y + ab}, P{x + ba, y - ba}};\n        for\
    \ (int h = 0; h < 6; ++h)\n            if (!seen.count(moves[h])) {\n        \
    \        if (queue.size() == max_states)\n                    throw std::length_error(\"\
    jug transfer state budget\");\n                seen.emplace(moves[h], queue.size());\n\
    \                queue.push_back({moves[h], i, static_cast<JugMove>(h)});\n  \
    \          }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoJugTransfer.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoJugTransfer.hpp
layout: document
title: "\u4E8C\u5909\u6570\u306E\u5BB9\u91CF\u8A2D\u5B9A\u30FB\u96F6\u5316\u30FB\u6700\
  \u5927\u79FB\u9001\u306B\u3088\u308B\u6700\u77ED\u72B6\u614B\u5909\u63DB"
---

## 問題

水差し2つの容量と初期・目標水量の組が与えられる。満たす・空にする・片方が空または他方が満杯になるまで注ぐ操作で、最短の手順を求める。

## API

`two_jug_transfer(capacity,from,to,max_states=200000)` は最短操作列、または不可能を返す。

水量は uint32_t。JugMove は fill_a/b, empty_a/b, pour_a_b/b_a の6種類。容量超過は invalid_argument、探索上限超過は length_error で不可能と区別する。初期状態は容器の中間水量でもよい。

## 計算量

$S$ は探索で訪れた水量対の数。最大でも容量和に比例する。 時間 $O(S\log S)$、領域 $O(S)$。

## なぜ正しいか

1手のあと、少なくとも片方は空または満杯となる。容量の積を確保せず、その境界上で実際に現れた状態だけを幅優先探索する。状態を両方の水量で表すため、目標を同時に満たす最少回数を答えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoJugTransfer.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=two_jug_transfer({3,5},{0,0},{3,2});assert(s && s->size()==2);
}
~~~
{% endraw %}
