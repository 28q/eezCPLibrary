---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch07.cpp
    title: tests/sequence_transport/batch07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TubePairUnload.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TubePairUnload.hpp
  bundledCode: "#line 2 \"daily/algorithm/TubePairUnload.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TubePairUnload.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TubePairUnload.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TubePairUnload.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\n// Each colour\
    \ occurs exactly twice. Tubes are listed top first.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>>\ntube_pair_unload(const std::vector<std::vector<int>> &tubes, int colors)\
    \ {\n    using namespace transport_detail;\n    check(colors >= 0);\n    int k\
    \ = size(tubes.size());\n    std::vector<int> freq(colors), waiting(colors, -1),\
    \ pos(k);\n    for (auto &t : tubes) {\n        (void)size(t.size());\n      \
    \  for (int c : t) {\n            check(0 <= c && c < colors);\n            check(++freq[c]\
    \ <= 2);\n        }\n    }\n    for (int a : freq)\n        check(a == 2);\n \
    \   std::vector<std::pair<int, int>> done;\n    auto expose = [&](int i) {\n \
    \       if (pos[i] == int(tubes[i].size()))\n            return;\n        int\
    \ c = tubes[i][pos[i]];\n        if (waiting[c] < 0)\n            waiting[c] =\
    \ i;\n        else {\n            done.emplace_back(waiting[c], i);\n        \
    \    waiting[c] = -1;\n        }\n    };\n    for (int i = 0; i < k; i++)\n  \
    \      expose(i);\n    for (std::size_t t = 0; t < done.size(); ++t) {\n     \
    \   auto [u, v] = done[t];\n        ++pos[u];\n        ++pos[v];\n        expose(u);\n\
    \        expose(v);\n    }\n    if (done.size() != std::size_t(colors))\n    \
    \    return std::nullopt;\n    return done;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TubePairUnload.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TubePairUnload.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\n// Each colour occurs exactly twice. Tubes are listed\
    \ top first.\ninline std::optional<std::vector<std::pair<int, int>>>\ntube_pair_unload(const\
    \ std::vector<std::vector<int>> &tubes, int colors) {\n    using namespace transport_detail;\n\
    \    check(colors >= 0);\n    int k = size(tubes.size());\n    std::vector<int>\
    \ freq(colors), waiting(colors, -1), pos(k);\n    for (auto &t : tubes) {\n  \
    \      (void)size(t.size());\n        for (int c : t) {\n            check(0 <=\
    \ c && c < colors);\n            check(++freq[c] <= 2);\n        }\n    }\n  \
    \  for (int a : freq)\n        check(a == 2);\n    std::vector<std::pair<int,\
    \ int>> done;\n    auto expose = [&](int i) {\n        if (pos[i] == int(tubes[i].size()))\n\
    \            return;\n        int c = tubes[i][pos[i]];\n        if (waiting[c]\
    \ < 0)\n            waiting[c] = i;\n        else {\n            done.emplace_back(waiting[c],\
    \ i);\n            waiting[c] = -1;\n        }\n    };\n    for (int i = 0; i\
    \ < k; i++)\n        expose(i);\n    for (std::size_t t = 0; t < done.size();\
    \ ++t) {\n        auto [u, v] = done[t];\n        ++pos[u];\n        ++pos[v];\n\
    \        expose(u);\n        expose(v);\n    }\n    if (done.size() != std::size_t(colors))\n\
    \        return std::nullopt;\n    return done;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TubePairUnload.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TubePairUnload.hpp
layout: document
title: "\u8907\u6570\u30B9\u30BF\u30C3\u30AF\u306E\u5148\u982D\u306E\u540C\u5024\u30DA\
  \u30A2\u3092\u524A\u9664\u3059\u308B\u5168\u7A7A\u5316\u5224\u5B9A"
---

## 問題

各色がちょうど2個ある筒の列に対し、異なる筒の先頭が同色なら同時に取り出し、全て空にできるか求める。

## API

`tube_pair_unload(tubes,colors)` は取り出す筒番号のペア列、不能なら `nullopt`を返す。

筒は上から順、色は0始まり。

## 計算量

N は色数、K は筒数。 時間 $O(N+K)$、領域 $O(N+K)$。

## なぜ正しいか

出そろった色の2球は他の色の操作に使えず、取り出しを先に行っても解を失わない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TubePairUnload.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=tube_pair_unload({ {0,1},{0,1} },2); assert(p && p->size()==2);
}
~~~
{% endraw %}
