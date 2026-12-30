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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuarantineCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuarantineCut.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeQuarantineCut.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuarantineCut.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuarantineCut.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TreeQuarantineCut.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\nstruct QuarantineCut {\n    std::uint64_t\
    \ cost;\n    std::vector<int> detached;\n};\ninline std::optional<QuarantineCut>\
    \ tree_quarantine_cut(std::span<const int> parent,\n                         \
    \                               std::span<const std::uint32_t> edge,\n       \
    \                                                 std::span<const int> infected)\
    \ {\n    using namespace transport_detail;\n    Tree t(parent);\n    check(parent.size()\
    \ == edge.size() && parent.size() == infected.size());\n    bits(infected);\n\
    \    if (infected[t.root])\n        return std::nullopt;\n    std::vector<U> dp(t.n);\n\
    \    std::vector<bool> cut(t.n);\n    for (auto it = t.order.rbegin(); it != t.order.rend();\
    \ ++it) {\n        int v = *it;\n        if (v != t.root && (infected[v] || dp[v]\
    \ > edge[v])) {\n            cut[v] = true;\n            dp[v] = edge[v];\n  \
    \      }\n        if (v != t.root)\n            dp[parent[v]] += dp[v];\n    }\n\
    \    QuarantineCut ans{dp[t.root], {}};\n    std::vector<int> q{t.root};\n   \
    \ for (std::size_t i = 0; i < q.size(); ++i)\n        for (int u : t.child[q[i]])\
    \ {\n            if (cut[u])\n                ans.detached.push_back(u);\n   \
    \         else\n                q.push_back(u);\n        }\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuarantineCut.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuarantineCut.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\nstruct QuarantineCut {\n    std::uint64_t cost;\n    std::vector<int> detached;\n\
    };\ninline std::optional<QuarantineCut> tree_quarantine_cut(std::span<const int>\
    \ parent,\n                                                        std::span<const\
    \ std::uint32_t> edge,\n                                                     \
    \   std::span<const int> infected) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);\n    check(parent.size() == edge.size() && parent.size()\
    \ == infected.size());\n    bits(infected);\n    if (infected[t.root])\n     \
    \   return std::nullopt;\n    std::vector<U> dp(t.n);\n    std::vector<bool> cut(t.n);\n\
    \    for (auto it = t.order.rbegin(); it != t.order.rend(); ++it) {\n        int\
    \ v = *it;\n        if (v != t.root && (infected[v] || dp[v] > edge[v])) {\n \
    \           cut[v] = true;\n            dp[v] = edge[v];\n        }\n        if\
    \ (v != t.root)\n            dp[parent[v]] += dp[v];\n    }\n    QuarantineCut\
    \ ans{dp[t.root], {}};\n    std::vector<int> q{t.root};\n    for (std::size_t\
    \ i = 0; i < q.size(); ++i)\n        for (int u : t.child[q[i]]) {\n         \
    \   if (cut[u])\n                ans.detached.push_back(u);\n            else\n\
    \                q.push_back(u);\n        }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeQuarantineCut.hpp
  requiredBy:
  - tests/sequence_transport/batch09.cpp
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeQuarantineCut.hpp
layout: document
title: "\u6728\u306E\u6839\u3068\u5168\u6307\u5B9A\u9802\u70B9\u3092\u5206\u96E2\u3059\
  \u308B\u6700\u5C0F\u8FBA\u30AB\u30C3\u30C8"
---

## 問題

木の感染源集合と各辺の遮断費用から、全感染源と根を分離する最小費用と遮断辺集合を求める。

## API

`tree_quarantine_cut(parent,edge,infected)` は最小費用と遮断辺の子側頂点列、根自身が感染源なら `nullopt`を返す。

根の parent は−1、根の辺費用は使わない。親辺を切ると子孫全体が隔離される。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

ある枝では親辺を切るか、親辺を残して各子の感染源を個別に隔離するかの二択。感染頂点では辺を残せない。後順で最小を選び、上から枝を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeQuarantineCut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=tree_quarantine_cut(std::vector<int>{-1,0,1},std::vector<std::uint32_t>{0,2,5},std::vector<int>{0,0,1}); assert(a && a->cost==2);
}
~~~
{% endraw %}
