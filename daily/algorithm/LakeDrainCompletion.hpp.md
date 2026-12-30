---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_64.cpp
    title: tests/sequence_transforms/range2_64.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch06.cpp
    title: tests/sequence_transport/batch06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LakeDrainCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LakeDrainCompletion.hpp
  bundledCode: "#line 2 \"daily/algorithm/LakeDrainCompletion.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LakeDrainCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LakeDrainCompletion.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LakeDrainCompletion.hpp\"\
    \n#include <optional>\n#include <set>\nnamespace eez::daily {\n// A rain day fills\
    \ its lake (spilling forbidden); a dry day may empty one currently full lake.\n\
    inline std::optional<std::vector<int>> lake_drain_completion(std::span<const int>\
    \ initially_full,\n                                                          \
    \   std::span<const int> finally_full,\n                                     \
    \                        std::span<const int> rain) {\n    using namespace transport_detail;\n\
    \    check(initially_full.size() == finally_full.size());\n    bits(initially_full);\n\
    \    bits(finally_full);\n    int n = size(initially_full.size()), d = size(rain.size());\n\
    \    std::vector<int> last(n, -2), assignment(d, -1);\n    std::set<int> free;\n\
    \    for (int i = 0; i < n; ++i)\n        if (initially_full[i])\n           \
    \ last[i] = -1;\n    auto drain = [&](int lake) {\n        auto it = free.upper_bound(last[lake]);\n\
    \        if (it == free.end())\n            return false;\n        assignment[*it]\
    \ = lake;\n        free.erase(it);\n        last[lake] = -2;\n        return true;\n\
    \    };\n    for (int k = 0; k < d; ++k) {\n        int v = rain[k];\n       \
    \ if (v == -1) {\n            free.insert(k);\n            continue;\n       \
    \ }\n        check(v >= 0 && v < n);\n        if (last[v] != -2 && !drain(v))\n\
    \            return std::nullopt;\n        last[v] = k;\n    }\n    std::vector<std::pair<int,\
    \ int>> tail;\n    for (int v = 0; v < n; ++v) {\n        if (finally_full[v]\
    \ && last[v] == -2)\n            return std::nullopt;\n        if (!finally_full[v]\
    \ && last[v] != -2)\n            tail.emplace_back(last[v], v);\n    }\n    std::sort(tail.rbegin(),\
    \ tail.rend());\n    for (auto [t, v] : tail) {\n        (void)t;\n        if\
    \ (!drain(v))\n            return std::nullopt;\n    }\n    return assignment;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LakeDrainCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LakeDrainCompletion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <set>\nnamespace\
    \ eez::daily {\n// A rain day fills its lake (spilling forbidden); a dry day may\
    \ empty one currently full lake.\ninline std::optional<std::vector<int>> lake_drain_completion(std::span<const\
    \ int> initially_full,\n                                                     \
    \        std::span<const int> finally_full,\n                                \
    \                             std::span<const int> rain) {\n    using namespace\
    \ transport_detail;\n    check(initially_full.size() == finally_full.size());\n\
    \    bits(initially_full);\n    bits(finally_full);\n    int n = size(initially_full.size()),\
    \ d = size(rain.size());\n    std::vector<int> last(n, -2), assignment(d, -1);\n\
    \    std::set<int> free;\n    for (int i = 0; i < n; ++i)\n        if (initially_full[i])\n\
    \            last[i] = -1;\n    auto drain = [&](int lake) {\n        auto it\
    \ = free.upper_bound(last[lake]);\n        if (it == free.end())\n           \
    \ return false;\n        assignment[*it] = lake;\n        free.erase(it);\n  \
    \      last[lake] = -2;\n        return true;\n    };\n    for (int k = 0; k <\
    \ d; ++k) {\n        int v = rain[k];\n        if (v == -1) {\n            free.insert(k);\n\
    \            continue;\n        }\n        check(v >= 0 && v < n);\n        if\
    \ (last[v] != -2 && !drain(v))\n            return std::nullopt;\n        last[v]\
    \ = k;\n    }\n    std::vector<std::pair<int, int>> tail;\n    for (int v = 0;\
    \ v < n; ++v) {\n        if (finally_full[v] && last[v] == -2)\n            return\
    \ std::nullopt;\n        if (!finally_full[v] && last[v] != -2)\n            tail.emplace_back(last[v],\
    \ v);\n    }\n    std::sort(tail.rbegin(), tail.rend());\n    for (auto [t, v]\
    \ : tail) {\n        (void)t;\n        if (!drain(v))\n            return std::nullopt;\n\
    \    }\n    return assignment;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LakeDrainCompletion.hpp
  requiredBy:
  - tests/sequence_transforms/range2_64.cpp
  - tests/sequence_transport/batch06.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LakeDrainCompletion.hpp
layout: document
title: "\u4E8C\u5024\u72B6\u614B\u306E\u8A2D\u5B9A\u30A4\u30D9\u30F3\u30C8\u3068\u4E00\
  \u6210\u5206\u89E3\u9664\u30A4\u30D9\u30F3\u30C8\u306E\u76EE\u6A19\u72B6\u614B\u5230\
  \u9054\u5224\u5B9A"
---

## 問題

各池の初期・最終の満水フラグと、降雨日・排水可能日の列が与えられる。満水の池への雨を一度も起こさず、各排水日に高々1池を空にして目標状態を作れるか求める。

## API

`lake_drain_completion(initially_full,finally_full,rain)` は可否・各日の排水対象を返す。

rain の −1 は自由な排水日、それ以外は0始まりの池番号。戻り値の各成分は実際に満水から空にする池、または −1（雨または何もしない）。初期に満水・最後も満水の指定も扱う。

## 計算量

$N$ は池数、$D$ は日数。 時間 $O((N+D)\log(N+D+1))$、領域 $O(N+D)$。

## なぜ正しいか

連続する満水イベントの間には必ず1回の排水が必要。雨を日順に処理し、直前の満水化より後にある最初の空き排水日を取ると、他の期限つき作業に後の日を残せる。最終的に空にする池も同様に各々の最後の満水化以降の空き日へ割り当てる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LakeDrainCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0},q{0,1},d{-1,1};
    auto s=lake_drain_completion(p,q,d);assert(s && (*s)[0]==0);
}
~~~
{% endraw %}
