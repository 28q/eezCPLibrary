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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SameLabelTransit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLabelTransit.hpp
  bundledCode: "#line 2 \"daily/algorithm/SameLabelTransit.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLabelTransit.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLabelTransit.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/SameLabelTransit.hpp\"\
    \n#include <map>\nnamespace eez::daily {\ninline std::vector<int> same_label_transit(std::span<const\
    \ int> labels, int s, int goal) {\n    using namespace transport_detail;\n   \
    \ int n = size(labels.size());\n    check(0 <= s && s < n && 0 <= goal && goal\
    \ < n);\n    std::map<int, std::vector<int>> groups;\n    for (int i = 0; i <\
    \ n; ++i)\n        groups[labels[i]].push_back(i);\n    std::vector<int> par(n,\
    \ -1), queue{s};\n    par[s] = s;\n    for (std::size_t i = 0; i < queue.size()\
    \ && par[goal] < 0; ++i) {\n        int u = queue[i];\n        auto visit = [&](int\
    \ v) {\n            if (v >= 0 && v < n && par[v] < 0) {\n                par[v]\
    \ = u;\n                queue.push_back(v);\n            }\n        };\n     \
    \   if (u)\n            visit(u - 1);\n        if (u < n - 1)\n            visit(u\
    \ + 1);\n        auto it = groups.find(labels[u]);\n        if (it != groups.end())\
    \ {\n            for (int v : it->second)\n                visit(v);\n       \
    \     groups.erase(it);\n        }\n    }\n    std::vector<int> out{goal};\n \
    \   while (out.back() != s)\n        out.push_back(par[out.back()]);\n    std::reverse(out.begin(),\
    \ out.end());\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLabelTransit.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLabelTransit.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\nnamespace eez::daily {\n\
    inline std::vector<int> same_label_transit(std::span<const int> labels, int s,\
    \ int goal) {\n    using namespace transport_detail;\n    int n = size(labels.size());\n\
    \    check(0 <= s && s < n && 0 <= goal && goal < n);\n    std::map<int, std::vector<int>>\
    \ groups;\n    for (int i = 0; i < n; ++i)\n        groups[labels[i]].push_back(i);\n\
    \    std::vector<int> par(n, -1), queue{s};\n    par[s] = s;\n    for (std::size_t\
    \ i = 0; i < queue.size() && par[goal] < 0; ++i) {\n        int u = queue[i];\n\
    \        auto visit = [&](int v) {\n            if (v >= 0 && v < n && par[v]\
    \ < 0) {\n                par[v] = u;\n                queue.push_back(v);\n \
    \           }\n        };\n        if (u)\n            visit(u - 1);\n       \
    \ if (u < n - 1)\n            visit(u + 1);\n        auto it = groups.find(labels[u]);\n\
    \        if (it != groups.end()) {\n            for (int v : it->second)\n   \
    \             visit(v);\n            groups.erase(it);\n        }\n    }\n   \
    \ std::vector<int> out{goal};\n    while (out.back() != s)\n        out.push_back(par[out.back()]);\n\
    \    std::reverse(out.begin(), out.end());\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SameLabelTransit.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SameLabelTransit.hpp
layout: document
title: "\u96A3\u63A5\u4F4D\u7F6E\u307E\u305F\u306F\u540C\u5024\u30E9\u30D9\u30EB\u3078\
  \u306E\u9077\u79FB\u3092\u8A31\u3059\u4E00\u6B21\u5143\u6700\u77ED\u8DEF"
---

## 問題

一直線に並ぶ駅のラベル列と始終点に対し、隣駅または同じラベルの任意駅への移動回数を最小化する。

## API

`same_label_transit(labels,start,goal)` は始終点を含む最短駅列を返す。

ラベルは任意の int。同色移動も隣への移動も一手。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

あるラベルの駅を初めて探索から取り出した時、そのラベルの全駅に最短候補を配れる。同じラベルを再展開する必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SameLabelTransit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=same_label_transit(std::vector<int>{4,2,3,4},0,3); assert(p.size()==2);
}
~~~
{% endraw %}
