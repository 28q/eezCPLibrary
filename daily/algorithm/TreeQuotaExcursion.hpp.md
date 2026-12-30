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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuotaExcursion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuotaExcursion.hpp
  bundledCode: "#line 2 \"daily/algorithm/TreeQuotaExcursion.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuotaExcursion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuotaExcursion.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TreeQuotaExcursion.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// Return to the supplied root\
    \ after actually visiting at least quota marked vertices.\ninline std::optional<std::uint64_t>\
    \ tree_quota_excursion(std::span<const int> parent,\n                        \
    \                                 std::span<const std::uint32_t> edge,\n     \
    \                                                    std::span<const int> mark,\
    \ int quota,\n                                                         std::size_t\
    \ budget = 20000000) {\n    using namespace transport_detail;\n    check(parent.size()\
    \ == edge.size() && edge.size() == mark.size() && quota >= 0);\n    bits(mark);\n\
    \    Tree t(parent);\n    if (std::count(mark.begin(), mark.end(), 1) < quota)\n\
    \        return std::nullopt;\n    if (quota == 0)\n        return U(0);\n   \
    \ if (std::size_t(t.n) > budget / (std::size_t(quota) + 1))\n        throw std::length_error(\"\
    tree quota budget\");\n    constexpr U inf = ~U(0);\n    std::vector<std::vector<U>>\
    \ dp(t.n);\n    for (auto it = t.order.rbegin(); it != t.order.rend(); ++it) {\n\
    \        int v = *it;\n        auto &cur = dp[v];\n        cur = {0};\n      \
    \  if (mark[v])\n            cur.push_back(0);\n        for (int u : t.child[v])\
    \ {\n            auto &sub = dp[u];\n            std::size_t k = std::min(std::size_t(quota),\
    \ cur.size() - 1 + sub.size() - 1);\n            auto next = cur;\n          \
    \  next.resize(k + 1, inf);\n            for (std::size_t i = 0; i < cur.size();\
    \ ++i)\n                if (cur[i] != inf)\n                    for (std::size_t\
    \ j = 1; j < sub.size(); ++j)\n                        if (sub[j] != inf) {\n\
    \                            auto &x = next[std::min(k, i + j)];\n           \
    \                 x = std::min(x, cur[i] + sub[j] + 2 * U(edge[u]));\n       \
    \                 }\n            cur.swap(next);\n            std::vector<U>().swap(sub);\n\
    \        }\n    }\n    return dp[t.root][quota];\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuotaExcursion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuotaExcursion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\nnamespace eez::daily\
    \ {\n// Return to the supplied root after actually visiting at least quota marked\
    \ vertices.\ninline std::optional<std::uint64_t> tree_quota_excursion(std::span<const\
    \ int> parent,\n                                                         std::span<const\
    \ std::uint32_t> edge,\n                                                     \
    \    std::span<const int> mark, int quota,\n                                 \
    \                        std::size_t budget = 20000000) {\n    using namespace\
    \ transport_detail;\n    check(parent.size() == edge.size() && edge.size() ==\
    \ mark.size() && quota >= 0);\n    bits(mark);\n    Tree t(parent);\n    if (std::count(mark.begin(),\
    \ mark.end(), 1) < quota)\n        return std::nullopt;\n    if (quota == 0)\n\
    \        return U(0);\n    if (std::size_t(t.n) > budget / (std::size_t(quota)\
    \ + 1))\n        throw std::length_error(\"tree quota budget\");\n    constexpr\
    \ U inf = ~U(0);\n    std::vector<std::vector<U>> dp(t.n);\n    for (auto it =\
    \ t.order.rbegin(); it != t.order.rend(); ++it) {\n        int v = *it;\n    \
    \    auto &cur = dp[v];\n        cur = {0};\n        if (mark[v])\n          \
    \  cur.push_back(0);\n        for (int u : t.child[v]) {\n            auto &sub\
    \ = dp[u];\n            std::size_t k = std::min(std::size_t(quota), cur.size()\
    \ - 1 + sub.size() - 1);\n            auto next = cur;\n            next.resize(k\
    \ + 1, inf);\n            for (std::size_t i = 0; i < cur.size(); ++i)\n     \
    \           if (cur[i] != inf)\n                    for (std::size_t j = 1; j\
    \ < sub.size(); ++j)\n                        if (sub[j] != inf) {\n         \
    \                   auto &x = next[std::min(k, i + j)];\n                    \
    \        x = std::min(x, cur[i] + sub[j] + 2 * U(edge[u]));\n                \
    \        }\n            cur.swap(next);\n            std::vector<U>().swap(sub);\n\
    \        }\n    }\n    return dp[t.root][quota];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TreeQuotaExcursion.hpp
  requiredBy:
  - tests/sequence_transport/batch08.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TreeQuotaExcursion.hpp
layout: document
title: "\u6728\u3067 K \u6307\u5B9A\u9802\u70B9\u4EE5\u4E0A\u3092\u542B\u3080\u6839\
  \u767A\u7740\u306E\u6700\u77ED\u9589\u6B69\u9053"
---

## 問題

重み付き木の根から歩き、印のある頂点を少なくとも K 個訪れて根に戻る。最小移動距離を求める。

## API

`tree_quota_excursion(parent,edge,mark,quota,budget=20000000)` は最小距離、印不足なら `nullopt`を返す。

根は parent が−1の頂点。edge は親までの非負32ビット費用で根の値は未使用。配列予算を超えると length_error。

## 計算量

N は頂点数、K は目標個数。 時間 $O(NK^2+N)$、領域 $O(NK+N)$。

## なぜ正しいか

帰還する歩行の使用辺は根付き連結部分木で、各辺を両方向に最低一度通る。必要な辺だけの往復でこの下界に一致するため、子部分木の回収数をナップサックで併合できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeQuotaExcursion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=tree_quota_excursion(std::vector<int>{-1,0,0},std::vector<std::uint32_t>{0,5,2},std::vector<int>{0,1,1},1); assert(v && *v==4);
}
~~~
{% endraw %}
