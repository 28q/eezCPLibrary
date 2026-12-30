---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch10.cpp
    title: tests/sequence_transport/batch10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WindAssistedVoyage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindAssistedVoyage.hpp
  bundledCode: "#line 2 \"daily/algorithm/WindAssistedVoyage.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindAssistedVoyage.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WindAssistedVoyage.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/WindAssistedVoyage.hpp\"\
    \n#include <string>\n#include <optional>\n#include <utility>\nnamespace eez::daily\
    \ {\n// Each day the cyclic wind moves the ship one unit and the captain may add\
    \ one cardinal step or stay.\ninline std::optional<std::int64_t> wind_assisted_voyage(int\
    \ sx, int sy, int tx, int ty,\n                                              \
    \          const std::string &wind) {\n    using namespace transport_detail;\n\
    \    using I = std::int64_t;\n    check(!wind.empty());\n    if (wind.size() >\
    \ 1000000)\n        throw std::length_error(\"wind period\");\n    int n = int(wind.size());\n\
    \    std::vector<std::pair<I, I>> p{{0, 0}};\n    for (char c : wind) {\n    \
    \    auto [x, y] = p.back();\n        if (c == 'U')\n            ++y;\n      \
    \  else if (c == 'D')\n            --y;\n        else if (c == 'L')\n        \
    \    --x;\n        else if (c == 'R')\n            ++x;\n        else\n      \
    \      check(false);\n        p.emplace_back(x, y);\n    }\n    I dx = I(tx) -\
    \ sx, dy = I(ty) - sy;\n    auto abs = [](I x) { return x < 0 ? -x : x; };\n \
    \   auto can = [&](I t) {\n        auto [x, y] = p[t % n];\n        return abs(dx\
    \ - x - t / n * p[n].first) + abs(dy - y - t / n * p[n].second) <= t;\n    };\n\
    \    I hi = (abs(dx) + abs(dy) + 1) * n, lo = -1;\n    if (!can(hi))\n       \
    \ return std::nullopt;\n    while (hi - lo > 1) {\n        I md = lo + (hi - lo)\
    \ / 2;\n        if (can(md))\n            hi = md;\n        else\n           \
    \ lo = md;\n    }\n    return hi;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindAssistedVoyage.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WindAssistedVoyage.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <string>\n#include <optional>\n\
    #include <utility>\nnamespace eez::daily {\n// Each day the cyclic wind moves\
    \ the ship one unit and the captain may add one cardinal step or stay.\ninline\
    \ std::optional<std::int64_t> wind_assisted_voyage(int sx, int sy, int tx, int\
    \ ty,\n                                                        const std::string\
    \ &wind) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n\
    \    check(!wind.empty());\n    if (wind.size() > 1000000)\n        throw std::length_error(\"\
    wind period\");\n    int n = int(wind.size());\n    std::vector<std::pair<I, I>>\
    \ p{{0, 0}};\n    for (char c : wind) {\n        auto [x, y] = p.back();\n   \
    \     if (c == 'U')\n            ++y;\n        else if (c == 'D')\n          \
    \  --y;\n        else if (c == 'L')\n            --x;\n        else if (c == 'R')\n\
    \            ++x;\n        else\n            check(false);\n        p.emplace_back(x,\
    \ y);\n    }\n    I dx = I(tx) - sx, dy = I(ty) - sy;\n    auto abs = [](I x)\
    \ { return x < 0 ? -x : x; };\n    auto can = [&](I t) {\n        auto [x, y]\
    \ = p[t % n];\n        return abs(dx - x - t / n * p[n].first) + abs(dy - y -\
    \ t / n * p[n].second) <= t;\n    };\n    I hi = (abs(dx) + abs(dy) + 1) * n,\
    \ lo = -1;\n    if (!can(hi))\n        return std::nullopt;\n    while (hi - lo\
    \ > 1) {\n        I md = lo + (hi - lo) / 2;\n        if (can(md))\n         \
    \   hi = md;\n        else\n            lo = md;\n    }\n    return hi;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WindAssistedVoyage.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WindAssistedVoyage.hpp
layout: document
title: "\u5468\u671F\u5F37\u5236\u79FB\u52D5\u3068\u4EFB\u610F\u5358\u4F4D\u79FB\u52D5\
  \u3067\u6307\u5B9A\u5EA7\u6A19\u3078\u81F3\u308B\u6700\u5C11\u6642\u523B"
---

## 問題

周期的な四方の風が毎日船を1マス運ぶ。さらに自力で1マス進むか停止できるとき、出発点から指定座標への最少日数を求める。

## API

`wind_assisted_voyage(sx,sy,tx,ty,wind)` は最少日数、到達不能なら `nullopt`を返す。

風は文字 U,D,L,R の非空周期で長さ100万以下。風を打ち消してその場に留まれる。

## 計算量

N は風の周期、D は初期距離。 時間 $O(N+\log(N(D+1)+2))$、領域 $O(N)$。

## なぜ正しいか

t 日後の可能な位置は風だけの位置を中心とした半径 t のマンハッタン球。初期距離 D に対し D+1 周期後には、周期の純移動が周期長より短ければ到達可能、同じなら以降の周期末の可否は変化しない。単調性で最初の日を探せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WindAssistedVoyage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(wind_assisted_voyage(0,0,4,0,"R")==2);
}
~~~
{% endraw %}
