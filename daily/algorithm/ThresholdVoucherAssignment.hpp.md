---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdVoucherAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdVoucherAssignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThresholdVoucherAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdVoucherAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_voucher_checkout_detail {\nusing U\
    \ = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_voucher_checkout_detail\ninline std::uint64_t minimum_voucher_checkout(std::span<const\
    \ std::uint32_t> prices,\n                                              std::span<const\
    \ std::uint32_t> low,\n                                              std::span<const\
    \ std::uint32_t> discount) {\n    using namespace minimum_voucher_checkout_detail;\n\
    \n    check(prices.size());\n    check(low.size());\n    check(discount.size());\n\
    \    if (low.size() != discount.size())\n        throw std::invalid_argument(\"\
    voucher lengths differ\");\n    std::vector<std::pair<U, U>> v;\n    for (std::size_t\
    \ i = 0; i < low.size(); ++i) {\n        if (discount[i] > low[i])\n         \
    \   throw std::invalid_argument(\"discount exceeds threshold\");\n        v.emplace_back(low[i],\
    \ discount[i]);\n    }\n    std::sort(v.begin(), v.end());\n    std::vector<std::uint32_t>\
    \ a(prices.begin(), prices.end());\n    std::sort(a.begin(), a.end());\n    std::vector<U>\
    \ heap;\n    std::size_t i = 0;\n    U cost = 0;\n    for (U x : a) {\n      \
    \  while (i < v.size() && v[i].first <= x) {\n            heap.push_back(v[i++].second);\n\
    \            std::push_heap(heap.begin(), heap.end());\n        }\n        cost\
    \ += x;\n        if (!heap.empty()) {\n            std::pop_heap(heap.begin(),\
    \ heap.end());\n            cost -= heap.back();\n            heap.pop_back();\n\
    \        }\n    }\n    return cost;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdVoucherAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdVoucherAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_voucher_checkout_detail {\nusing U\
    \ = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_voucher_checkout_detail\ninline std::uint64_t minimum_voucher_checkout(std::span<const\
    \ std::uint32_t> prices,\n                                              std::span<const\
    \ std::uint32_t> low,\n                                              std::span<const\
    \ std::uint32_t> discount) {\n    using namespace minimum_voucher_checkout_detail;\n\
    \n    check(prices.size());\n    check(low.size());\n    check(discount.size());\n\
    \    if (low.size() != discount.size())\n        throw std::invalid_argument(\"\
    voucher lengths differ\");\n    std::vector<std::pair<U, U>> v;\n    for (std::size_t\
    \ i = 0; i < low.size(); ++i) {\n        if (discount[i] > low[i])\n         \
    \   throw std::invalid_argument(\"discount exceeds threshold\");\n        v.emplace_back(low[i],\
    \ discount[i]);\n    }\n    std::sort(v.begin(), v.end());\n    std::vector<std::uint32_t>\
    \ a(prices.begin(), prices.end());\n    std::sort(a.begin(), a.end());\n    std::vector<U>\
    \ heap;\n    std::size_t i = 0;\n    U cost = 0;\n    for (U x : a) {\n      \
    \  while (i < v.size() && v[i].first <= x) {\n            heap.push_back(v[i++].second);\n\
    \            std::push_heap(heap.begin(), heap.end());\n        }\n        cost\
    \ += x;\n        if (!heap.empty()) {\n            std::pop_heap(heap.begin(),\
    \ heap.end());\n            cost -= heap.back();\n            heap.pop_back();\n\
    \        }\n    }\n    return cost;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdVoucherAssignment.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdVoucherAssignment.hpp
layout: document
title: "\u4FA1\u683C\u3057\u304D\u3044\u5024\u4ED8\u304D\u5272\u5F15\u5238\u3092 1\
  \ \u5546\u54C1 1 \u679A\u305A\u3064\u914D\u308B"
---

各商品の価格と、各券の使用可能な最低価格・割引額が与えられる。券は 1 回限りで、1 商品に高々 1 枚使える。 全品の最小支払額を求める。

## API

名前空間は `eez::daily`。`minimum_voucher_checkout(prices,minimum,discount)`。券数不一致・割引額が最低価格を超える入力は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ThresholdVoucherAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_voucher_checkout(A{100,120},A{80,110},A{30,70})==120);
}
~~~

## 正当性と計算量

安い商品から順に、この価格で使える割引券を追加し、最も割引の大きい券を使う。後でその券を使う解でも、先に使い、もともと早い側に割り当てていた券と交換できる。安い商品で有効な券は高い商品でも有効なので、損はしない。

商品・券の合計数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
