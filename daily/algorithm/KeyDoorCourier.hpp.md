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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorCourier.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorCourier.hpp
  bundledCode: "#line 2 \"daily/algorithm/KeyDoorCourier.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorCourier.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorCourier.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/KeyDoorCourier.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\nstruct KeyDoorArc\
    \ {\n    int from, to;\n    unsigned need;\n};\n// Unit directed corridors; entering\
    \ a room permanently collects all its colored keys.\ninline std::optional<std::vector<int>>\
    \ key_door_courier(std::span<const unsigned> keys,\n                         \
    \                               std::span<const KeyDoorArc> arcs, int colors,\n\
    \                                                        int source, int target,\n\
    \                                                        std::size_t max_states\
    \ = 2000000) {\n    using namespace transport_detail;\n    const int n = size(keys.size());\n\
    \    int m = size(arcs.size());\n    check(colors >= 0 && colors <= 20);\n   \
    \ auto valid = [n](int x) { return x >= 0 && x < n; };\n    check(valid(source)\
    \ && valid(target));\n    const int masks = 1 << colors;\n    if (std::size_t(n)\
    \ >\n        std::min(max_states, std::size_t(std::numeric_limits<int>::max()))\
    \ / std::size_t(masks))\n        throw std::length_error(\"key states\");\n  \
    \  for (unsigned k : keys)\n        check(k < unsigned(masks));\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (int i = 0; i < m; ++i) {\n        auto [u, v, k] = arcs[i];\n\
    \        check(valid(u) && valid(v) && k < unsigned(masks));\n        adj[u].push_back(i);\n\
    \    }\n    std::vector<int> parent(n * masks, -1), via(n * masks), queue{source\
    \ * masks + int(keys[source])};\n    parent[queue[0]] = queue[0];\n    for (std::size_t\
    \ i = 0; i < queue.size(); ++i) {\n        int z = queue[i], u = z / masks;\n\
    \        unsigned have = unsigned(z % masks);\n        if (u == target) {\n  \
    \          std::vector<int> w;\n            for (; parent[z] != z; z = parent[z])\n\
    \                w.push_back(via[z]);\n            std::reverse(w.begin(), w.end());\n\
    \            return w;\n        }\n        for (int id : adj[u]) {\n         \
    \   auto [a, b, k] = arcs[id];\n            (void)a;\n            if ((have &\
    \ k) != k)\n                continue;\n            int y = b * masks + int(have\
    \ | keys[b]);\n            if (parent[y] < 0) {\n                parent[y] = z;\n\
    \                via[y] = id;\n                queue.push_back(y);\n         \
    \   }\n        }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KeyDoorCourier.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/KeyDoorCourier.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\nstruct KeyDoorArc {\n    int from, to;\n    unsigned need;\n\
    };\n// Unit directed corridors; entering a room permanently collects all its colored\
    \ keys.\ninline std::optional<std::vector<int>> key_door_courier(std::span<const\
    \ unsigned> keys,\n                                                        std::span<const\
    \ KeyDoorArc> arcs, int colors,\n                                            \
    \            int source, int target,\n                                       \
    \                 std::size_t max_states = 2000000) {\n    using namespace transport_detail;\n\
    \    const int n = size(keys.size());\n    int m = size(arcs.size());\n    check(colors\
    \ >= 0 && colors <= 20);\n    auto valid = [n](int x) { return x >= 0 && x < n;\
    \ };\n    check(valid(source) && valid(target));\n    const int masks = 1 << colors;\n\
    \    if (std::size_t(n) >\n        std::min(max_states, std::size_t(std::numeric_limits<int>::max()))\
    \ / std::size_t(masks))\n        throw std::length_error(\"key states\");\n  \
    \  for (unsigned k : keys)\n        check(k < unsigned(masks));\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (int i = 0; i < m; ++i) {\n        auto [u, v, k] = arcs[i];\n\
    \        check(valid(u) && valid(v) && k < unsigned(masks));\n        adj[u].push_back(i);\n\
    \    }\n    std::vector<int> parent(n * masks, -1), via(n * masks), queue{source\
    \ * masks + int(keys[source])};\n    parent[queue[0]] = queue[0];\n    for (std::size_t\
    \ i = 0; i < queue.size(); ++i) {\n        int z = queue[i], u = z / masks;\n\
    \        unsigned have = unsigned(z % masks);\n        if (u == target) {\n  \
    \          std::vector<int> w;\n            for (; parent[z] != z; z = parent[z])\n\
    \                w.push_back(via[z]);\n            std::reverse(w.begin(), w.end());\n\
    \            return w;\n        }\n        for (int id : adj[u]) {\n         \
    \   auto [a, b, k] = arcs[id];\n            (void)a;\n            if ((have &\
    \ k) != k)\n                continue;\n            int y = b * masks + int(have\
    \ | keys[b]);\n            if (parent[y] < 0) {\n                parent[y] = z;\n\
    \                via[y] = id;\n                queue.push_back(y);\n         \
    \   }\n        }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/KeyDoorCourier.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KeyDoorCourier.hpp
layout: document
title: "\u9802\u70B9\u30E9\u30D9\u30EB\u306E\u53D6\u5F97\u3068\u8FBA\u306E\u5FC5\u8981\
  \u30E9\u30D9\u30EB\u96C6\u5408\u4ED8\u304D\u6709\u5411\u30B0\u30E9\u30D5\u6700\u77ED\
  \u8DEF"
---

## 問題

各部屋の鍵と各有向通路に必要な色集合が与えられる。鍵を持ち歩きながら配達員が始点から終点へ行く最少移動手順を求める。

## API

`key_door_courier(keys,arcs,colors,source,target,max_states=2000000)` は最少移動の入力通路番号列、または不可能を返す。

キーは物理パズルの色を表すビット集合で、20色以下。部屋の入口で全鍵を取得（始点も含む）。消費や施錠し直しはない。通路には必要な色が全てそろえば入れる。頂点数×色集合数の上限超過は length_error。

## 計算量

$N,M,C$ は部屋数・通路数・色数。 時間 $O(2^C(N+M))$、領域 $O(N2^C+M)$。

## なぜ正しいか

部屋と取得色集合の組だけで今後可能な移動が決まる。各通路で必要色を調べ、到着した部屋の色を和集合にして、単位費用の幅優先探索を行う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/KeyDoorCourier.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> keys{0,1,0};std::vector<KeyDoorArc> e{ {0,1,0},{1,2,1}};
    auto p=key_door_courier(keys,e,1,0,2);assert(p && p->size()==2);
}
~~~
{% endraw %}
