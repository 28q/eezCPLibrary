---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dyadic_field_and_cover.cpp
    title: tests/daily_dyadic_field_and_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/CoinSystemCanonicality.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/CoinSystemCanonicality.hpp
  bundledCode: "#line 2 \"daily/optimization/CoinSystemCanonicality.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/CoinSystemCanonicality.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CoinGreedyCounterexample {\n    std::uint64_t amount;\n    std::vector<std::uint64_t>\
    \ greedy,better;\n};\n\n// Descending denominations ending in 1. Pearson's complete\
    \ candidate family.\ninline std::optional<CoinGreedyCounterexample> coin_greedy_counterexample(\n\
    \    std::span<const std::uint64_t> coins) {\n    using U=std::uint64_t;\n   \
    \ if(coins.empty() || coins.back()!=1 || coins.front()>(U{1}<<63))\n        throw\
    \ std::invalid_argument(\"invalid denomination range\");\n    for(std::size_t\
    \ i=1;i<coins.size();++i)\n        if(coins[i-1]<=coins[i]) throw std::invalid_argument(\"\
    denominations must strictly decrease\");\n    std::vector<U> g(coins.size()),w(coins.size());\n\
    \    const auto greedy=[&](U x,std::vector<U>& out) {\n        U count=0;\n  \
    \      for(std::size_t k=0;k<coins.size();++k) {\n            out[k]=x/coins[k];\
    \ x%=coins[k]; count+=out[k];\n        }\n        return count;\n    };\n    for(std::size_t\
    \ i=1;i<coins.size();++i) {\n        greedy(coins[i-1]-1,g);\n        U prefix_value=0,prefix_count=0;\n\
    \        for(std::size_t j=i;j<coins.size();++j) {\n            prefix_value+=g[j]*coins[j];\n\
    \            prefix_count+=g[j];\n            const auto v=prefix_value+coins[j];\n\
    \            if(greedy(v,w)>prefix_count+1) {\n                ++g[j];\n     \
    \           for(auto k=j+1;k<coins.size();++k) g[k]=0;\n                return\
    \ CoinGreedyCounterexample{v,std::move(w),std::move(g)};\n            }\n    \
    \    }\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/CoinSystemCanonicality.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/CoinSystemCanonicality.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CoinGreedyCounterexample {\n    std::uint64_t amount;\n    std::vector<std::uint64_t>\
    \ greedy,better;\n};\n\n// Descending denominations ending in 1. Pearson's complete\
    \ candidate family.\ninline std::optional<CoinGreedyCounterexample> coin_greedy_counterexample(\n\
    \    std::span<const std::uint64_t> coins) {\n    using U=std::uint64_t;\n   \
    \ if(coins.empty() || coins.back()!=1 || coins.front()>(U{1}<<63))\n        throw\
    \ std::invalid_argument(\"invalid denomination range\");\n    for(std::size_t\
    \ i=1;i<coins.size();++i)\n        if(coins[i-1]<=coins[i]) throw std::invalid_argument(\"\
    denominations must strictly decrease\");\n    std::vector<U> g(coins.size()),w(coins.size());\n\
    \    const auto greedy=[&](U x,std::vector<U>& out) {\n        U count=0;\n  \
    \      for(std::size_t k=0;k<coins.size();++k) {\n            out[k]=x/coins[k];\
    \ x%=coins[k]; count+=out[k];\n        }\n        return count;\n    };\n    for(std::size_t\
    \ i=1;i<coins.size();++i) {\n        greedy(coins[i-1]-1,g);\n        U prefix_value=0,prefix_count=0;\n\
    \        for(std::size_t j=i;j<coins.size();++j) {\n            prefix_value+=g[j]*coins[j];\n\
    \            prefix_count+=g[j];\n            const auto v=prefix_value+coins[j];\n\
    \            if(greedy(v,w)>prefix_count+1) {\n                ++g[j];\n     \
    \           for(auto k=j+1;k<coins.size();++k) g[k]=0;\n                return\
    \ CoinGreedyCounterexample{v,std::move(w),std::move(g)};\n            }\n    \
    \    }\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/CoinSystemCanonicality.hpp
  requiredBy:
  - tests/daily_dyadic_field_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/CoinSystemCanonicality.hpp
layout: document
title: "\u786C\u8CA8\u306E\u8CAA\u6B32\u6CD5\u304C\u6700\u9069\u304B\u5224\u5B9A"
---

## 問題

額面 1 を含む硬貨の額面列が与えられる。大きな額面から取る貪欲法が任意の金額で最小枚数になるか判定し、失敗するなら反例を求める。

## API

`coin_greedy_counterexample(coins)`

入力は `span<const uint64_t>`。空ではなく、厳密降順、末尾は1、最大額面は $2^{63}$ 以下。条件に反すると `std::invalid_argument`。
各硬貨を無制限に使える。並べ替えや重複除去は行わない。
`nullopt` ならすべての金額で貪欲法が最適。それ以外では `amount` と、入力順に各額面を使う枚数 `greedy`, `better` を返す。
より少ない硬貨の構成を返すが、その金額や構成が最小という保証はしない。\(m\) は額面の種類数。

参考: [Pearson, A Polynomial-time Algorithm for the Change-Making Problem](https://ecommons.cornell.edu/entities/publication/4546a9d5-f224-4503-82bf-5b6a088d65ac)。

## 計算量

時間 \(O(m^3)\)、領域 \(O(m)\)

## 使用例

~~~cpp
#include "daily/optimization/CoinSystemCanonicality.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> coins{4,3,1};
    const auto x=eez::daily::coin_greedy_counterexample(coins);
    assert(x && x->amount==6 && x->better[1]==2);
}
~~~
