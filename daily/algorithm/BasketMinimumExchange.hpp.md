---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_01.cpp
    title: tests/sequence_operations_multiset_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BasketMinimumExchange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BasketMinimumExchange.hpp
  bundledCode: "#line 2 \"daily/algorithm/BasketMinimumExchange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BasketMinimumExchange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nnamespace minimum_basket_exchange_cost_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace minimum_basket_exchange_cost_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_basket_exchange_cost(std::span<const std::uint32_t> a, std::span<const\
    \ std::uint32_t> b) {\n    using namespace minimum_basket_exchange_cost_detail;\n\
    \    check(a.size()); check(b.size()); if(a.size()!=b.size()) return std::nullopt;\n\
    \    if(a.empty()) return 0;\n    std::map<std::uint32_t,std::int64_t> net;\n\
    \    for(auto x:a) ++net[x];\n    for(auto x:b) --net[x];\n    U total=0,m=net.begin()->first;\n\
    \    for(auto [x,d]:net) {\n        (void)x; if(d%2) return std::nullopt; total+=U(d<0?-d:d)/2;\n\
    \    }\n    U left=total/2,cost=0;\n    for(auto [x,d]:net) {\n        U take=std::min(left,U(d<0?-d:d)/2);\n\
    \        cost+=take*std::min<U>(x,2*m); left-=take;\n        if(!left) break;\n\
    \    }\n    return cost;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BasketMinimumExchange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BasketMinimumExchange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nnamespace minimum_basket_exchange_cost_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace minimum_basket_exchange_cost_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_basket_exchange_cost(std::span<const std::uint32_t> a, std::span<const\
    \ std::uint32_t> b) {\n    using namespace minimum_basket_exchange_cost_detail;\n\
    \    check(a.size()); check(b.size()); if(a.size()!=b.size()) return std::nullopt;\n\
    \    if(a.empty()) return 0;\n    std::map<std::uint32_t,std::int64_t> net;\n\
    \    for(auto x:a) ++net[x];\n    for(auto x:b) --net[x];\n    U total=0,m=net.begin()->first;\n\
    \    for(auto [x,d]:net) {\n        (void)x; if(d%2) return std::nullopt; total+=U(d<0?-d:d)/2;\n\
    \    }\n    U left=total/2,cost=0;\n    for(auto [x,d]:net) {\n        U take=std::min(left,U(d<0?-d:d)/2);\n\
    \        cost+=take*std::min<U>(x,2*m); left-=take;\n        if(!left) break;\n\
    \    }\n    return cost;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BasketMinimumExchange.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BasketMinimumExchange.hpp
layout: document
title: "\u4E8C\u591A\u91CD\u96C6\u5408\u9593\u306E\u8981\u7D20\u4EA4\u63DB\u306B\u3088\
  \u308B\u4E00\u81F4\u306E\u6700\u5C0F\u8CBB\u7528"
---

非負整数の 2 袋から 1 個ずつ選び交換する。コストは交換する 2 値の小さい方である。 両袋の多重集合を一致させる最小コストを求める。

## API

名前空間は `eez::daily`。`minimum_basket_exchange_cost(a,b)`。長さ不一致または達成不能なら `nullopt`。値 0 の品も通常通り使える。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BasketMinimumExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_basket_exchange_cost(A{1,4,4},A{1,7,7})==2);
}
~~~

## 正当性と計算量

各値の合計個数が偶数なら、各袋が送り出す余剰は確定する。両側の余剰を合わせ $2t$ 個とする。直接交換は小さい側で支払い、全体の最小値 $m$ を経由すればどの組も $2m$ で交換できる。安い側 $t$ 個と高い側 $t$ 個を分け、互いに異なる袋同士を組める（両袋の余剰は各 $t$ 個）。これで安い側それぞれの $\min(x,2m)$ の和を達成。下界を示すため、交換列を品に名前を付けて追う。移動が必要な $2t$ 品をカバーする交換のうち、双方とも初めてカバーする回は最大 $t$ 組で、両者中の安い値を払う。一方だけを初めてカバーする回は $m$ 以上。2 品同時にカバーした $s$ 回が使った小さい値は相異なる $s$ 品の値であり、残り $2t-2s$ 品には $m$ ずつかかる。従って最安 $t$ 個の各値を $2m$ で打ち切った和を下回れない。

片方の要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
