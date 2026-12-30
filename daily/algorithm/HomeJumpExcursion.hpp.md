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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HomeJumpExcursion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomeJumpExcursion.hpp
  bundledCode: "#line 2 \"daily/algorithm/HomeJumpExcursion.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomeJumpExcursion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomeJumpExcursion.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/HomeJumpExcursion.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Nonnegative road; fixed forward/backward\
    \ strides, no two backwards in a row.\ninline std::optional<int> home_jump_excursion(int\
    \ forward, int back, int goal,\n                                             \
    \ std::span<const int> forbidden,\n                                          \
    \    std::size_t budget = 3000000) {\n    using namespace transport_detail;\n\
    \    check(forward > 0 && back > 0 && goal >= 0);\n    int mx = goal;\n    for\
    \ (int v : forbidden) {\n        check(v >= 0);\n        mx = std::max(mx, v);\n\
    \    }\n    std::int64_t cap = std::int64_t(mx) + forward + back;\n    if (cap\
    \ >= (std::numeric_limits<int>::max() / 2) - 1 || std::uint64_t(cap + 1) > budget)\n\
    \        throw std::length_error(\"home jump state budget\");\n    std::vector<bool>\
    \ bad(std::size_t(cap) + 1);\n    for (int v : forbidden)\n        bad[v] = true;\n\
    \    if (bad[0] || bad[goal])\n        return std::nullopt;\n    int top = int(cap);\n\
    \    std::vector<int> d(std::size_t(top + 1) * 2, -1), q { 0 };\n    d[0] = 0;\n\
    \    for (std::size_t i = 0; i < q.size(); ++i) {\n        int s = q[i], x = s\
    \ / 2;\n        if (x == goal)\n            return d[s];\n        auto visit =\
    \ [&](int j, int b) {\n            int t = 2 * j + b;\n            if (!bad[j]\
    \ && d[t] < 0) {\n                d[t] = d[s] + 1;\n                q.push_back(t);\n\
    \            }\n        };\n        if (x <= top - forward)\n            visit(x\
    \ + forward, 0);\n        if (!(s & 1) && x >= back)\n            visit(x - back,\
    \ 1);\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomeJumpExcursion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomeJumpExcursion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// Nonnegative road; fixed forward/backward strides, no two backwards in\
    \ a row.\ninline std::optional<int> home_jump_excursion(int forward, int back,\
    \ int goal,\n                                              std::span<const int>\
    \ forbidden,\n                                              std::size_t budget\
    \ = 3000000) {\n    using namespace transport_detail;\n    check(forward > 0 &&\
    \ back > 0 && goal >= 0);\n    int mx = goal;\n    for (int v : forbidden) {\n\
    \        check(v >= 0);\n        mx = std::max(mx, v);\n    }\n    std::int64_t\
    \ cap = std::int64_t(mx) + forward + back;\n    if (cap >= (std::numeric_limits<int>::max()\
    \ / 2) - 1 || std::uint64_t(cap + 1) > budget)\n        throw std::length_error(\"\
    home jump state budget\");\n    std::vector<bool> bad(std::size_t(cap) + 1);\n\
    \    for (int v : forbidden)\n        bad[v] = true;\n    if (bad[0] || bad[goal])\n\
    \        return std::nullopt;\n    int top = int(cap);\n    std::vector<int> d(std::size_t(top\
    \ + 1) * 2, -1), q { 0 };\n    d[0] = 0;\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n        int s = q[i], x = s / 2;\n        if (x == goal)\n         \
    \   return d[s];\n        auto visit = [&](int j, int b) {\n            int t\
    \ = 2 * j + b;\n            if (!bad[j] && d[t] < 0) {\n                d[t] =\
    \ d[s] + 1;\n                q.push_back(t);\n            }\n        };\n    \
    \    if (x <= top - forward)\n            visit(x + forward, 0);\n        if (!(s\
    \ & 1) && x >= back)\n            visit(x - back, 1);\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/HomeJumpExcursion.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HomeJumpExcursion.hpp
layout: document
title: "\u9023\u7D9A\u5F8C\u65B9\u30B8\u30E3\u30F3\u30D7\u7981\u6B62\u30FB\u7981\u6B62\
  \u5EA7\u6A19\u4ED8\u304D\u4E00\u6B21\u5143\u6700\u77ED\u8DEF"
---

## 問題

非負整数直線上で前進幅 a と後退幅 b が固定され、連続後退と禁止座標への着地を避けて目標座標に着く最少回数を求める。

## API

`home_jump_excursion(forward,back,goal,forbidden,budget=3000000)` は最少回数、不能なら `nullopt`を返す。

座標0から開始。禁止点が出発点や終点にあれば不能。探索上限が指定予算外なら length_error。

## 計算量

F は禁止点数。H は目標と最大禁止座標の大きい方に前進幅・後退幅を足した値。 時間 $O(H+F)$、領域 $O(H)$。

## なぜ正しいか

位置と直前が後退かを組にして幅優先探索する。a≧b なら目標より b を超えて進むと戻れない。a＜b のとき目標と禁止点すべてを越えた領域では、高すぎる山の後退をその直前の前進と入れ替えても同じ長さで合法に下げられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HomeJumpExcursion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=home_jump_excursion(3,2,5,std::vector<int>{}); assert(v && *v==5);
}
~~~
{% endraw %}
