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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuardStackMargin.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardStackMargin.hpp
  bundledCode: "#line 2 \"daily/algorithm/GuardStackMargin.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardStackMargin.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuardStackMargin.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/GuardStackMargin.hpp\"\
    \n#include <bit>\n#include <optional>\nnamespace eez::daily {\nstruct GuardCrate\
    \ {\n    std::uint32_t height, weight, strength;\n};\nstruct GuardStack {\n  \
    \  std::uint64_t margin;\n    std::vector<int> bottom_to_top;\n};\ninline std::optional<GuardStack>\
    \ guard_stack_margin(std::span<const GuardCrate> boxes,\n                    \
    \                                std::uint64_t required) {\n    using namespace\
    \ transport_detail;\n    int n = size(boxes.size());\n    check(required > 0);\n\
    \    if (n > 20)\n        throw std::length_error(\"guard stack maximum 20\");\n\
    \    int s = 1 << n;\n    std::vector<std::int64_t> d(s, -1);\n    d[0] = std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<U> height(s);\n    std::vector<int> add(s, -1);\n    int best\
    \ = -1;\n    for (int m = 1; m < s; ++m) {\n        int bit = std::countr_zero(unsigned(m));\n\
    \        height[m] = height[m ^ (1 << bit)] + boxes[bit].height;\n        for\
    \ (int j = 0; j < n; ++j)\n            if (m >> j & 1) {\n                auto\
    \ slack = d[m ^ (1 << j)];\n                if (slack < boxes[j].weight)\n   \
    \                 continue;\n                auto val = std::min<std::int64_t>(slack\
    \ - boxes[j].weight, boxes[j].strength);\n                if (val > d[m]) {\n\
    \                    d[m] = val;\n                    add[m] = j;\n          \
    \      }\n            }\n        if (height[m] >= required && d[m] >= 0 && (best\
    \ < 0 || d[best] < d[m]))\n            best = m;\n    }\n    if (best < 0)\n \
    \       return std::nullopt;\n    GuardStack out{U(d[best]), {}};\n    for (int\
    \ m = best; m;) {\n        int j = add[m];\n        out.bottom_to_top.push_back(j);\n\
    \        m ^= 1 << j;\n    }\n    std::reverse(out.bottom_to_top.begin(), out.bottom_to_top.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardStackMargin.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuardStackMargin.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <optional>\nnamespace\
    \ eez::daily {\nstruct GuardCrate {\n    std::uint32_t height, weight, strength;\n\
    };\nstruct GuardStack {\n    std::uint64_t margin;\n    std::vector<int> bottom_to_top;\n\
    };\ninline std::optional<GuardStack> guard_stack_margin(std::span<const GuardCrate>\
    \ boxes,\n                                                    std::uint64_t required)\
    \ {\n    using namespace transport_detail;\n    int n = size(boxes.size());\n\
    \    check(required > 0);\n    if (n > 20)\n        throw std::length_error(\"\
    guard stack maximum 20\");\n    int s = 1 << n;\n    std::vector<std::int64_t>\
    \ d(s, -1);\n    d[0] = std::numeric_limits<std::int64_t>::max();\n    std::vector<U>\
    \ height(s);\n    std::vector<int> add(s, -1);\n    int best = -1;\n    for (int\
    \ m = 1; m < s; ++m) {\n        int bit = std::countr_zero(unsigned(m));\n   \
    \     height[m] = height[m ^ (1 << bit)] + boxes[bit].height;\n        for (int\
    \ j = 0; j < n; ++j)\n            if (m >> j & 1) {\n                auto slack\
    \ = d[m ^ (1 << j)];\n                if (slack < boxes[j].weight)\n         \
    \           continue;\n                auto val = std::min<std::int64_t>(slack\
    \ - boxes[j].weight, boxes[j].strength);\n                if (val > d[m]) {\n\
    \                    d[m] = val;\n                    add[m] = j;\n          \
    \      }\n            }\n        if (height[m] >= required && d[m] >= 0 && (best\
    \ < 0 || d[best] < d[m]))\n            best = m;\n    }\n    if (best < 0)\n \
    \       return std::nullopt;\n    GuardStack out{U(d[best]), {}};\n    for (int\
    \ m = best; m;) {\n        int j = add[m];\n        out.bottom_to_top.push_back(j);\n\
    \        m ^= 1 << j;\n    }\n    std::reverse(out.bottom_to_top.begin(), out.bottom_to_top.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/GuardStackMargin.hpp
  requiredBy:
  - tests/sequence_transport/batch10.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuardStackMargin.hpp
layout: document
title: "\u9AD8\u3055\u4E0B\u9650\u30FB\u7D2F\u7A4D\u91CD\u307F\u5236\u7D04\u4ED8\u304D\
  \u30B9\u30BF\u30C3\u30AF\u9806\u5E8F\u306E\u4F59\u88D5\u6700\u5927\u5316"
---

## 問題

荷物ごとの高さ・重さ・上に載せられる限度と必要高さに対し、指定高さに達する積み方で全段の耐荷重の余裕の最小値を最大化する。

## API

`guard_stack_margin(boxes,required)` は最大余裕と下からの荷物番号列、不能なら `nullopt`を返す。

荷物は20個以下、必要高さは正。余裕が負になる積み方は不可。同じ荷物は一度だけ。

## 計算量

N は入力要素数。 時間 $O(N2^N)$、領域 $O(2^N)$。

## なぜ正しいか

使った集合が同じなら全段の余裕の最小値が大きい積み方が常に有利。新しい荷を最上段に足すと既存の最小余裕から新しい重さを引き、新しい荷の耐荷重と比較すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GuardStackMargin.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=guard_stack_margin(std::vector<GuardCrate>{ {2,4,8},{3,2,6} },5); assert(a && a->margin==6);
}
~~~
{% endraw %}
