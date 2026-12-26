---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingItemKnapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiminishingItemKnapsack.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiminishingItemKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingItemKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t diminishing_item_knapsack(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> types,std::uint32_t capacity){\n   \
    \ using U=std::uint64_t;if(U(capacity)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"capacity table\");\n    std::map<std::uint32_t,std::priority_queue<std::uint32_t>>\
    \ groups;for(auto [w,v]:types){if(!w)throw std::invalid_argument(\"positive item\
    \ weight\");if(w<=capacity&&v>1)groups[w].push(v-1);}\n    std::vector<U> dp(std::size_t(capacity)+1);for(auto&[w,heap]:groups){std::vector<U>\
    \ gain(1);while(!heap.empty()&&gain.size()<=capacity/w){auto x=heap.top();heap.pop();gain.push_back(gain.back()+x);if(x>2)heap.push(x-2);}\n\
    \        for(std::size_t cap=dp.size();cap-->w;)for(std::size_t k=1;k<gain.size()&&k<=cap/w;++k)dp[cap]=std::max(dp[cap],dp[cap-k*w]+gain[k]);}\n\
    \    return dp.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiminishingItemKnapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingItemKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::uint64_t diminishing_item_knapsack(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> types,std::uint32_t capacity){\n   \
    \ using U=std::uint64_t;if(U(capacity)+1>std::numeric_limits<std::size_t>::max())throw\
    \ std::length_error(\"capacity table\");\n    std::map<std::uint32_t,std::priority_queue<std::uint32_t>>\
    \ groups;for(auto [w,v]:types){if(!w)throw std::invalid_argument(\"positive item\
    \ weight\");if(w<=capacity&&v>1)groups[w].push(v-1);}\n    std::vector<U> dp(std::size_t(capacity)+1);for(auto&[w,heap]:groups){std::vector<U>\
    \ gain(1);while(!heap.empty()&&gain.size()<=capacity/w){auto x=heap.top();heap.pop();gain.push_back(gain.back()+x);if(x>2)heap.push(x-2);}\n\
    \        for(std::size_t cap=dp.size();cap-->w;)for(std::size_t k=1;k<gain.size()&&k<=cap/w;++k)dp[cap]=std::max(dp[cap],dp[cap-k*w]+gain[k]);}\n\
    \    return dp.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiminishingItemKnapsack.hpp
  requiredBy:
  - tests/multiset_expansion_09_samples.cpp
  - tests/multiset_expansion_09.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiminishingItemKnapsack.hpp
layout: document
title: "\u540C\u3058\u578B\u3092\u8CB7\u3046\u307B\u3069\u4FA1\u5024\u304C\u9013\u6E1B\
  \u3059\u308B\u54C1\u3092\u91CD\u3055\u4E88\u7B97\u3067\u9078\u3076"
---

種類 $i$ を $k$ 個買うと重さは $kw_i$、価値は $kv_i-k^2$。何も買わなくてもよい。 重さの合計が上限以下の最大価値を求める。

## API

`diminishing_item_knapsack(types,capacity)`。重さは正32ビット、価値係数・容量は非負32ビット。返値は64ビット。

~~~cpp
#include "daily/algorithm/DiminishingItemKnapsack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,5},{3,7} }; assert(diminishing_item_knapsack(a,6)==10);
}
~~~

## 正当性と計算量

一種類の限界価値は $v_i-1,v_i-3,\ldots$ と降順。同じ重さ $w$ の品をまとめると、$k$ 個の最大価値は正の限界価値全体の上位 $k$ 個の和である。各列の先頭をヒープで順に取り出すことは個数の前提も満たす。重さ群ごとの累積最適値を通常の選択DPで結合する。

容量 $B$、種類数 $N$ に対して時間 $O(N\log(N+2)+(B^2+B\log(N+2))\log(B+2))$、空間 $O(N+B)$。
