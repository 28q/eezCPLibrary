---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch08.cpp
    title: tests/sequence_transport/batch08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SnowBootWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SnowBootWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/SnowBootWalk.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SnowBootWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SnowBootWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/SnowBootWalk.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\nstruct SnowBoot {\n    int depth,\
    \ step;\n};\n// Each later boot can replace the current one at a tile supported\
    \ by BOTH boots.\ninline std::optional<int> snow_boot_walk(std::span<const int>\
    \ tiles, std::span<const SnowBoot> boots) {\n    using namespace transport_detail;\n\
    \    int n = size(tiles.size()), b = size(boots.size());\n    check(n > 0);\n\
    \    for (int a : tiles)\n        check(a >= 0);\n    for (auto boot : boots)\n\
    \        check(boot.depth >= 0 && boot.step >= 0);\n    if (!b || tiles[0] > boots[0].depth)\n\
    \        return std::nullopt;\n    std::vector<bool> reached(n);\n    reached[0]\
    \ = true;\n    for (int h = 0; h < b; ++h) {\n        auto boot = boots[h];\n\
    \        int last = -1;\n        for (int i = 0; i < n; ++i)\n            if (tiles[i]\
    \ <= boot.depth) {\n                if (reached[i] || (last >= 0 && i - last <=\
    \ boot.step)) {\n                    last = i;\n                    reached[i]\
    \ = true;\n                    if (i == n - 1)\n                        return\
    \ h;\n                }\n            }\n    }\n    return std::nullopt;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SnowBootWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SnowBootWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\nstruct SnowBoot {\n    int depth, step;\n};\n// Each later boot can replace\
    \ the current one at a tile supported by BOTH boots.\ninline std::optional<int>\
    \ snow_boot_walk(std::span<const int> tiles, std::span<const SnowBoot> boots)\
    \ {\n    using namespace transport_detail;\n    int n = size(tiles.size()), b\
    \ = size(boots.size());\n    check(n > 0);\n    for (int a : tiles)\n        check(a\
    \ >= 0);\n    for (auto boot : boots)\n        check(boot.depth >= 0 && boot.step\
    \ >= 0);\n    if (!b || tiles[0] > boots[0].depth)\n        return std::nullopt;\n\
    \    std::vector<bool> reached(n);\n    reached[0] = true;\n    for (int h = 0;\
    \ h < b; ++h) {\n        auto boot = boots[h];\n        int last = -1;\n     \
    \   for (int i = 0; i < n; ++i)\n            if (tiles[i] <= boot.depth) {\n \
    \               if (reached[i] || (last >= 0 && i - last <= boot.step)) {\n  \
    \                  last = i;\n                    reached[i] = true;\n       \
    \             if (i == n - 1)\n                        return h;\n           \
    \     }\n            }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SnowBootWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SnowBootWalk.hpp
layout: document
title: "\u9806\u5E8F\u4ED8\u304D\u95BE\u5024\u30FB\u8DF3\u8E8D\u5E45\u3092\u5207\u308A\
  \u66FF\u3048\u308B\u4E00\u6B21\u5143\u6700\u5C11\u5207\u66FF\u56DE\u6570"
---

## 問題

雪の深さの列と順序付きの長靴に対し、耐雪深と最大歩幅を守って終点に着くために捨てる靴の最少足数を求める。

## API

`snow_boot_walk(tiles,boots)` は最後に使う靴番号、不能なら `nullopt`を返す。

0番から開始。後ろの靴へ飛ばして履き替え可。履き替え地点は脱ぐ靴・履く靴の両方にとって安全でなければならない。

## 計算量

N は地点数、B は靴数。 時間 $O(NB)$、領域 $O(N)$。

## なぜ正しいか

各靴について、それ以前に到達済みの地点で履き替えられる。そこから、その靴で踏める直近の到達地点との距離を照合しながら前向きに閉包を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SnowBootWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=snow_boot_walk(std::vector<int>{0,5,0},std::vector<SnowBoot>{ {0,1},{0,2} }); assert(v && *v==1);
}
~~~
{% endraw %}
