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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LinePegCapture.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePegCapture.hpp
  bundledCode: "#line 2 \"daily/algorithm/LinePegCapture.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePegCapture.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinePegCapture.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LinePegCapture.hpp\"\
    \n#include <bit>\n#include <optional>\n#include <utility>\nnamespace eez::daily\
    \ {\n// Jump over an adjacent peg into an empty slot; remove the jumped peg.\n\
    inline std::optional<std::vector<std::pair<int, int>>> line_peg_capture(std::span<const\
    \ int> p,\n                                                                  \
    \      std::span<const int> q) {\n    using namespace transport_detail;\n    check(p.size()\
    \ == q.size());\n    bits(p);\n    bits(q);\n    if (p.size() > 22)\n        throw\
    \ std::length_error(\"peg capture: N > 22\");\n    const auto n = static_cast<int>(p.size());\n\
    \    unsigned a = 0, b = 0;\n    for (int i = 0; i < n; ++i) {\n        a |= unsigned(p[i])\
    \ << i;\n        b |= unsigned(q[i]) << i;\n    }\n    const int want = std::popcount(b);\n\
    \    std::vector<std::pair<int, int>> moves;\n    if (a == b)\n        return\
    \ moves;\n    if (std::popcount(a) <= want)\n        return std::nullopt;\n  \
    \  std::vector<bool> dead(1U << n);\n    auto rec = [&](auto &&self, unsigned\
    \ s, int left) -> bool {\n        if (left == want)\n            return s == b;\n\
    \        if (dead[s])\n            return false;\n        for (int i = 0; i +\
    \ 2 < n; ++i) {\n            const unsigned k = (s >> i) & 7;\n            if\
    \ (k != 3 && k != 6)\n                continue;\n            moves.emplace_back(k\
    \ == 3 ? i : i + 2, k == 3 ? i + 2 : i);\n            if (self(self, s ^ (7U <<\
    \ i), left - 1))\n                return true;\n            moves.pop_back();\n\
    \        }\n        dead[s] = true;\n        return false;\n    };\n    if (rec(rec,\
    \ a, std::popcount(a)))\n        return moves;\n    return std::nullopt;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePegCapture.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinePegCapture.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <optional>\n#include\
    \ <utility>\nnamespace eez::daily {\n// Jump over an adjacent peg into an empty\
    \ slot; remove the jumped peg.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>> line_peg_capture(std::span<const int> p,\n                          \
    \                                              std::span<const int> q) {\n   \
    \ using namespace transport_detail;\n    check(p.size() == q.size());\n    bits(p);\n\
    \    bits(q);\n    if (p.size() > 22)\n        throw std::length_error(\"peg capture:\
    \ N > 22\");\n    const auto n = static_cast<int>(p.size());\n    unsigned a =\
    \ 0, b = 0;\n    for (int i = 0; i < n; ++i) {\n        a |= unsigned(p[i]) <<\
    \ i;\n        b |= unsigned(q[i]) << i;\n    }\n    const int want = std::popcount(b);\n\
    \    std::vector<std::pair<int, int>> moves;\n    if (a == b)\n        return\
    \ moves;\n    if (std::popcount(a) <= want)\n        return std::nullopt;\n  \
    \  std::vector<bool> dead(1U << n);\n    auto rec = [&](auto &&self, unsigned\
    \ s, int left) -> bool {\n        if (left == want)\n            return s == b;\n\
    \        if (dead[s])\n            return false;\n        for (int i = 0; i +\
    \ 2 < n; ++i) {\n            const unsigned k = (s >> i) & 7;\n            if\
    \ (k != 3 && k != 6)\n                continue;\n            moves.emplace_back(k\
    \ == 3 ? i : i + 2, k == 3 ? i + 2 : i);\n            if (self(self, s ^ (7U <<\
    \ i), left - 1))\n                return true;\n            moves.pop_back();\n\
    \        }\n        dead[s] = true;\n        return false;\n    };\n    if (rec(rec,\
    \ a, std::popcount(a)))\n        return moves;\n    return std::nullopt;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LinePegCapture.hpp
  requiredBy:
  - tests/sequence_transport/batch03.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LinePegCapture.hpp
layout: document
title: "\u96A3\u306E\u99D2\u3092\u98DB\u3073\u8D8A\u3048\u3066\u53D6\u308A\u9664\u304D\
  \u6307\u5B9A\u914D\u7F6E\u3092\u4F5C\u308B"
---

## 問題

長さ22以下の一次元盤と0/1配置 $P,Q$ が与えられる。駒が隣の駒を越えて空きマスへ着地し、越えた駒を除いて $Q$ を作る手順を求める。

## API

`line_peg_capture(p,q)` は可否・飛ぶ駒の始点と着地点を返す。

非二値や長さ違いは invalid_argument。22を超えると length_error とし、不可能とは区別する。1操作で駒数が1減るので、成功する手順の長さはすべて同じ。

## 計算量

N は入力要素数。 時間 $O(N2^N)$、領域 $O(2^N)$。

## なぜ正しいか

各長さ3の並びで 110→001 または 011→100 だけを許す。盤面をビット列にし、駒数が目標に達したら一致を確認する。全遷移で駒数が減るので、失敗済み盤面を記録した深さ優先探索で完全に判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LinePegCapture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,0}, q{0,0,1};
    auto s=line_peg_capture(p,q);assert(s && s->size()==1);
}
~~~
{% endraw %}
