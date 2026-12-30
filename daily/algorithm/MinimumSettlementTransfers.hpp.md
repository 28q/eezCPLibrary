---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch04.cpp
    title: tests/sequence_transport/batch04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSettlementTransfers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSettlementTransfers.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumSettlementTransfers.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSettlementTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSettlementTransfers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/MinimumSettlementTransfers.hpp\"\
    \n#include <optional>\n#include <bit>\nnamespace eez::daily {\nstruct SettlementTransfer\
    \ {\n    int from, to;\n    std::uint32_t amount;\n};\n// Transfer any positive\
    \ amount from one nonnegative account to another; minimize transfer count.\ninline\
    \ std::optional<std::vector<SettlementTransfer>>\nminimum_settlement_transfers(std::span<const\
    \ std::uint32_t> p, std::span<const std::uint32_t> q) {\n    using namespace transport_detail;\n\
    \    check(p.size() == q.size());\n    const int n = size(p.size());\n    using\
    \ I = std::int64_t;\n    std::vector<I> d;\n    std::vector<int> ids;\n    I total\
    \ = 0;\n    for (int i = 0; i < n; ++i)\n        if (p[i] != q[i]) {\n       \
    \     d.push_back(I(p[i]) - q[i]);\n            ids.push_back(i);\n          \
    \  total += d.back();\n        }\n    if (total)\n        return std::nullopt;\n\
    \    if (d.size() > 20)\n        throw std::length_error(\"settlement: more than\
    \ 20 nonzero balances\");\n    unsigned bound = 1U << d.size();\n    std::vector<I>\
    \ sum(bound);\n    std::vector<unsigned char> dp(bound), pick(bound);\n    for\
    \ (unsigned s = 1; s < bound; ++s) {\n        unsigned low = s & -s;\n       \
    \ sum[s] = sum[s - low] + d[std::countr_zero(low)];\n        int best = -1;\n\
    \        for (unsigned v = s; v; v &= v - 1) {\n            int j = std::countr_zero(v);\n\
    \            int score = dp[s ^ (1U << j)];\n            if (score > best) {\n\
    \                best = score;\n                pick[s] = static_cast<unsigned\
    \ char>(j);\n            }\n        }\n        dp[s] = static_cast<unsigned char>(best\
    \ + (sum[s] == 0));\n    }\n    std::vector<int> order;\n    for (unsigned s =\
    \ bound - 1; s;) {\n        int i = pick[s];\n        order.push_back(i);\n  \
    \      s ^= 1U << i;\n    }\n    std::reverse(order.begin(), order.end());\n \
    \   std::vector<int> pos, neg;\n    std::vector<SettlementTransfer> ans;\n   \
    \ I bal = 0;\n    for (int v : order) {\n        bal += d[v];\n        (d[v] >\
    \ 0 ? pos : neg).push_back(v);\n        if (bal)\n            continue;\n    \
    \    while (!pos.empty()) {\n            int a = pos.back(), b = neg.back();\n\
    \            I x = std::min(d[a], -d[b]);\n            ans.push_back({ids[a],\
    \ ids[b], static_cast<std::uint32_t>(x)});\n            d[a] -= x;\n         \
    \   d[b] += x;\n            if (!d[a])\n                pos.pop_back();\n    \
    \        if (!d[b])\n                neg.pop_back();\n        }\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSettlementTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSettlementTransfers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <bit>\nnamespace\
    \ eez::daily {\nstruct SettlementTransfer {\n    int from, to;\n    std::uint32_t\
    \ amount;\n};\n// Transfer any positive amount from one nonnegative account to\
    \ another; minimize transfer count.\ninline std::optional<std::vector<SettlementTransfer>>\n\
    minimum_settlement_transfers(std::span<const std::uint32_t> p, std::span<const\
    \ std::uint32_t> q) {\n    using namespace transport_detail;\n    check(p.size()\
    \ == q.size());\n    const int n = size(p.size());\n    using I = std::int64_t;\n\
    \    std::vector<I> d;\n    std::vector<int> ids;\n    I total = 0;\n    for (int\
    \ i = 0; i < n; ++i)\n        if (p[i] != q[i]) {\n            d.push_back(I(p[i])\
    \ - q[i]);\n            ids.push_back(i);\n            total += d.back();\n  \
    \      }\n    if (total)\n        return std::nullopt;\n    if (d.size() > 20)\n\
    \        throw std::length_error(\"settlement: more than 20 nonzero balances\"\
    );\n    unsigned bound = 1U << d.size();\n    std::vector<I> sum(bound);\n   \
    \ std::vector<unsigned char> dp(bound), pick(bound);\n    for (unsigned s = 1;\
    \ s < bound; ++s) {\n        unsigned low = s & -s;\n        sum[s] = sum[s -\
    \ low] + d[std::countr_zero(low)];\n        int best = -1;\n        for (unsigned\
    \ v = s; v; v &= v - 1) {\n            int j = std::countr_zero(v);\n        \
    \    int score = dp[s ^ (1U << j)];\n            if (score > best) {\n       \
    \         best = score;\n                pick[s] = static_cast<unsigned char>(j);\n\
    \            }\n        }\n        dp[s] = static_cast<unsigned char>(best + (sum[s]\
    \ == 0));\n    }\n    std::vector<int> order;\n    for (unsigned s = bound - 1;\
    \ s;) {\n        int i = pick[s];\n        order.push_back(i);\n        s ^= 1U\
    \ << i;\n    }\n    std::reverse(order.begin(), order.end());\n    std::vector<int>\
    \ pos, neg;\n    std::vector<SettlementTransfer> ans;\n    I bal = 0;\n    for\
    \ (int v : order) {\n        bal += d[v];\n        (d[v] > 0 ? pos : neg).push_back(v);\n\
    \        if (bal)\n            continue;\n        while (!pos.empty()) {\n   \
    \         int a = pos.back(), b = neg.back();\n            I x = std::min(d[a],\
    \ -d[b]);\n            ans.push_back({ids[a], ids[b], static_cast<std::uint32_t>(x)});\n\
    \            d[a] -= x;\n            d[b] += x;\n            if (!d[a])\n    \
    \            pos.pop_back();\n            if (!d[b])\n                neg.pop_back();\n\
    \        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumSettlementTransfers.hpp
  requiredBy:
  - tests/sequence_transport/batch04.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumSettlementTransfers.hpp
layout: document
title: "\u4EFB\u610F\u4E8C\u8981\u7D20\u9593\u306E\u79FB\u9001\u306B\u3088\u308B\u5168\
  \u6B8B\u9AD8\u96F6\u5316\u306E\u6700\u5C11\u64CD\u4F5C\u6570"
---

## 問題

非負の初期残高 $P$ と目標残高 $Q$ が与えられる。任意の相手への正額振替を繰り返し、途中も残高を負にせず $Q$ を作る最少回数と手順を求める。

## API

`minimum_settlement_transfers(p,q)` は最少振替回数の送金手順を返す。

各残高は uint32_t。差額0の口座を除いた数が20を超え、かつ合計が整合する場合は length_error。総額不一致は nullopt。結果は (from,to,amount)。実金融の決済APIではない。

## 計算量

$D$ は非零差額の数（20以下）、$N$ は全口座数。 時間 $O(N+D2^D)$、領域 $O(N+2^D)$。

## なぜ正しいか

振替グラフの各連結成分は差額和が0。非零差額口座を Z 個の零和グループに分割すると、各グループで余剰と不足を順次突き合わせ、高々 D−Z 回で精算できる。逆に成分をつなぐだけでこの回数は必要。部分集合DPで並べたときの零和接頭辞数を最大化すれば最適な分割が求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumSettlementTransfers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{6,1,0}, q{0,3,4};
    auto plan=minimum_settlement_transfers(p,q);assert(plan && plan->size()==2);
}
~~~
{% endraw %}
