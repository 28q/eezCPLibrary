---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_01.cpp
    title: tests/sequence_transforms/range_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicIntervalFlipCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicIntervalFlipCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicIntervalFlipCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicIntervalFlipCost.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DyadicFlipAnswer\
    \ {std::int64_t cost;std::vector<std::size_t> heap_nodes;};\n// N is a power of\
    \ two. Root=1, children of v=2v,2v+1, leaf i=N+i.\n// price has 2N entries; index\
    \ zero is unused, -1 prohibits the interval.\ninline std::optional<DyadicFlipAnswer>\
    \ dyadic_interval_flip_cost(\n        std::span<const int> p, std::span<const\
    \ int> q,std::span<const int> price) {\n    const auto n=p.size();\n    if (n!=q.size()\
    \ || (n && (n&(n-1)))) return std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max())/2)\
    \ throw std::length_error(\"sequence too long\");\n    if (price.size()!=2*n)\
    \ return std::nullopt;\n    if (!n) return DyadicFlipAnswer{0,{}};\n    for (std::size_t\
    \ i=0;i<n;++i)\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return\
    \ std::nullopt;\n    constexpr auto INF=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::array<std::int64_t,2>> dp(2*n);\n    std::vector<std::array<bool,2>>\
    \ take(2*n);\n    for (std::size_t v=2*n;--v;) {\n        if (price[v]<-1) return\
    \ std::nullopt;\n        std::int64_t below[2];\n        for (int s=0;s<2;++s)\
    \ {\n            if (v>=n) below[s]=((p[v-n]^s)==q[v-n]?0:INF);\n            else\
    \ {\n                const auto a=dp[2*v][s],b=dp[2*v+1][s];\n               \
    \ below[s]=(a==INF || b==INF)?INF:a+b;\n            }\n        }\n        for\
    \ (int s=0;s<2;++s) {\n            const auto alt=(price[v]<0 || below[1-s]==INF)?INF:below[1-s]+price[v];\n\
    \            take[v][s]=alt<below[s];dp[v][s]=std::min(alt,below[s]);\n      \
    \  }\n    }\n    if (dp[1][0]==INF) return std::nullopt;\n    DyadicFlipAnswer\
    \ ans{dp[1][0],{}};\n    std::vector<std::pair<std::size_t,int>> todo;\n    todo.emplace_back(1,0);\n\
    \    while (!todo.empty()) {\n        auto [v,s]=todo.back();todo.pop_back();\n\
    \        if(take[v][s]) {ans.heap_nodes.push_back(v);s^=1;}\n        if(v<n) {todo.emplace_back(2*v+1,s);todo.emplace_back(2*v,s);}\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicIntervalFlipCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicIntervalFlipCost.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct DyadicFlipAnswer\
    \ {std::int64_t cost;std::vector<std::size_t> heap_nodes;};\n// N is a power of\
    \ two. Root=1, children of v=2v,2v+1, leaf i=N+i.\n// price has 2N entries; index\
    \ zero is unused, -1 prohibits the interval.\ninline std::optional<DyadicFlipAnswer>\
    \ dyadic_interval_flip_cost(\n        std::span<const int> p, std::span<const\
    \ int> q,std::span<const int> price) {\n    const auto n=p.size();\n    if (n!=q.size()\
    \ || (n && (n&(n-1)))) return std::nullopt;\n    if (n>std::size_t(std::numeric_limits<int>::max())/2)\
    \ throw std::length_error(\"sequence too long\");\n    if (price.size()!=2*n)\
    \ return std::nullopt;\n    if (!n) return DyadicFlipAnswer{0,{}};\n    for (std::size_t\
    \ i=0;i<n;++i)\n        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return\
    \ std::nullopt;\n    constexpr auto INF=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::array<std::int64_t,2>> dp(2*n);\n    std::vector<std::array<bool,2>>\
    \ take(2*n);\n    for (std::size_t v=2*n;--v;) {\n        if (price[v]<-1) return\
    \ std::nullopt;\n        std::int64_t below[2];\n        for (int s=0;s<2;++s)\
    \ {\n            if (v>=n) below[s]=((p[v-n]^s)==q[v-n]?0:INF);\n            else\
    \ {\n                const auto a=dp[2*v][s],b=dp[2*v+1][s];\n               \
    \ below[s]=(a==INF || b==INF)?INF:a+b;\n            }\n        }\n        for\
    \ (int s=0;s<2;++s) {\n            const auto alt=(price[v]<0 || below[1-s]==INF)?INF:below[1-s]+price[v];\n\
    \            take[v][s]=alt<below[s];dp[v][s]=std::min(alt,below[s]);\n      \
    \  }\n    }\n    if (dp[1][0]==INF) return std::nullopt;\n    DyadicFlipAnswer\
    \ ans{dp[1][0],{}};\n    std::vector<std::pair<std::size_t,int>> todo;\n    todo.emplace_back(1,0);\n\
    \    while (!todo.empty()) {\n        auto [v,s]=todo.back();todo.pop_back();\n\
    \        if(take[v][s]) {ans.heap_nodes.push_back(v);s^=1;}\n        if(v<n) {todo.emplace_back(2*v+1,s);todo.emplace_back(2*v,s);}\n\
    \    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicIntervalFlipCost.hpp
  requiredBy:
  - tests/sequence_transforms/range_01.cpp
  timestamp: '2026-12-25 01:47:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicIntervalFlipCost.hpp
layout: document
title: "\u4E8C\u5206\u533A\u9593\u3060\u3051\u3092\u53CD\u8EE2\u3059\u308B\u6700\u5C0F\
  \u8CBB\u7528"
---

長さが 2 の冪の二値列に対し、完全二分木の節点に対応する区間だけを反転して一致させる最小費用を求める。

## API

`eez::daily::dyadic_interval_flip_cost(p,q,price)`

price は 2N 要素。添字 0 は未使用で根が 1、葉 i が N+i。−1 は押せない区間、他は非負の int。空列には空の価格表を渡す。長さ違い・非二値・形状や価格の不正・到達不能は `std::nullopt`。 $N>\lfloor\mathrm{INT\_MAX}/2\rfloor$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/DyadicIntervalFlipCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,1,1,1}, c{0,3,2,2,2,2,2,2};
    auto a=dyadic_interval_flip_cost(p,q,c);
    assert(a && a->cost==3 && a->heap_nodes.front()==1);
}
~~~

## 成立する理由

ある節点より上から届く反転は偶奇だけが重要。節点の区間を使わないときは同じ偶奇で左右の最小費用を足す。使う場合は偶奇を反転して同様に足し、その節点の価格を加える。葉では最終ビットを直接確認し、根から選択を復元する。禁止節点を使う枝は除く。
