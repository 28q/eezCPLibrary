---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch09.cpp
    title: tests/sequence_transport/batch09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchLitRoomAccess.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchLitRoomAccess.hpp
  bundledCode: "#line 2 \"daily/algorithm/SwitchLitRoomAccess.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchLitRoomAccess.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchLitRoomAccess.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/SwitchLitRoomAccess.hpp\"\
    \nnamespace eez::daily {\nstruct LitRoomState {\n    std::vector<bool> lit, entered;\n\
    \    std::vector<int> discovery;\n};\ninline LitRoomState switch_lit_room_access(const\
    \ std::vector<std::vector<int>> &walk,\n                                     \
    \      const std::vector<std::vector<int>> &lights,\n                        \
    \                   std::span<const int> on, int start) {\n    using namespace\
    \ transport_detail;\n    int n = size(walk.size());\n    check(lights.size() ==\
    \ walk.size() && on.size() == walk.size() && 0 <= start && start < n);\n    bits(on);\n\
    \    for (auto *g : {&walk, &lights})\n        for (auto &a : *g)\n          \
    \  for (int v : a)\n                check(v >= 0 && v < n);\n    LitRoomState\
    \ a{std::vector<bool>(on.begin(), on.end()), std::vector<bool>(n), {}};\n    std::vector<bool>\
    \ access(n);\n    access[start] = true;\n    auto tryadd = [&](int v) {\n    \
    \    if (access[v] && a.lit[v] && !a.entered[v]) {\n            a.entered[v] =\
    \ true;\n            a.discovery.push_back(v);\n        }\n    };\n    tryadd(start);\n\
    \    for (std::size_t i = 0; i < a.discovery.size(); ++i) {\n        int u = a.discovery[i];\n\
    \        for (int v : lights[u]) {\n            a.lit[v] = true;\n           \
    \ tryadd(v);\n        }\n        for (int v : walk[u]) {\n            access[v]\
    \ = true;\n            tryadd(v);\n        }\n    }\n    return a;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchLitRoomAccess.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchLitRoomAccess.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\nnamespace eez::daily {\nstruct LitRoomState\
    \ {\n    std::vector<bool> lit, entered;\n    std::vector<int> discovery;\n};\n\
    inline LitRoomState switch_lit_room_access(const std::vector<std::vector<int>>\
    \ &walk,\n                                           const std::vector<std::vector<int>>\
    \ &lights,\n                                           std::span<const int> on,\
    \ int start) {\n    using namespace transport_detail;\n    int n = size(walk.size());\n\
    \    check(lights.size() == walk.size() && on.size() == walk.size() && 0 <= start\
    \ && start < n);\n    bits(on);\n    for (auto *g : {&walk, &lights})\n      \
    \  for (auto &a : *g)\n            for (int v : a)\n                check(v >=\
    \ 0 && v < n);\n    LitRoomState a{std::vector<bool>(on.begin(), on.end()), std::vector<bool>(n),\
    \ {}};\n    std::vector<bool> access(n);\n    access[start] = true;\n    auto\
    \ tryadd = [&](int v) {\n        if (access[v] && a.lit[v] && !a.entered[v]) {\n\
    \            a.entered[v] = true;\n            a.discovery.push_back(v);\n   \
    \     }\n    };\n    tryadd(start);\n    for (std::size_t i = 0; i < a.discovery.size();\
    \ ++i) {\n        int u = a.discovery[i];\n        for (int v : lights[u]) {\n\
    \            a.lit[v] = true;\n            tryadd(v);\n        }\n        for\
    \ (int v : walk[u]) {\n            access[v] = true;\n            tryadd(v);\n\
    \        }\n    }\n    return a;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SwitchLitRoomAccess.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwitchLitRoomAccess.hpp
layout: document
title: "\u9802\u70B9\u8A2A\u554F\u306B\u3088\u308B\u8A31\u53EF\u9802\u70B9\u96C6\u5408\
  \u306E\u8FFD\u52A0\u3092\u4F34\u3046\u5230\u9054\u9589\u5305"
---

## 問題


グラフの通路辺、初期の進入許可頂点、各頂点を訪問したとき許可状態にする頂点集合が与えられる。許可済みの隣接頂点へ進み、その頂点からの許可追加を反復する。 最終許可集合 `lit`、到達集合 `entered`、発見順 `discovery` を返す。

## API

`switch_lit_room_access(walk,lights,on,start)` は点灯集合 lit、進入集合 entered、発見順 discoveryを返す。

無向通路なら1人の調査員でよい。有向では到達済み各部屋から追加の調査員を出せる設定。開始室も明るい必要がある。

## 計算量

N は部屋数、M は通路数、S はスイッチ数。 時間 $O(N+M+S)$、領域 $O(N)$。

## なぜ正しいか

部屋が進入可能になる条件は、点灯済みかつ到達済み部屋から通路があること（開始室を除く）。両条件はいずれも単調で、後から満たされた瞬間にだけキューへ入れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SwitchLitRoomAccess.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=switch_lit_room_access({ {1},{} },{ {1},{} },std::vector<int>{1,0},0); assert(a.entered[1]);
}
~~~
{% endraw %}
