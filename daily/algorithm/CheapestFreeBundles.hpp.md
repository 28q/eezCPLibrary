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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestFreeBundles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestFreeBundles.hpp
  bundledCode: "#line 2 \"daily/algorithm/CheapestFreeBundles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestFreeBundles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_bundle_receipt_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_bundle_receipt_detail\ninline std::uint64_t minimum_bundle_receipt(std::span<const\
    \ std::uint32_t> p, std::uint32_t k,\n                                       \
    \     std::uint32_t free_count) {\n    using namespace minimum_bundle_receipt_detail;\n\
    \n    check(p.size());\n    if (!k || free_count > k)\n        throw std::invalid_argument(\"\
    invalid bundle parameters\");\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.rbegin(), a.rend());\n    std::size_t bundled = a.size() / k\
    \ * k;\n    U cost = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n    \
    \    if (i >= bundled || i % k < k - free_count)\n            cost += a[i];\n\
    \    return cost;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestFreeBundles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestFreeBundles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_bundle_receipt_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_bundle_receipt_detail\ninline std::uint64_t minimum_bundle_receipt(std::span<const\
    \ std::uint32_t> p, std::uint32_t k,\n                                       \
    \     std::uint32_t free_count) {\n    using namespace minimum_bundle_receipt_detail;\n\
    \n    check(p.size());\n    if (!k || free_count > k)\n        throw std::invalid_argument(\"\
    invalid bundle parameters\");\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.rbegin(), a.rend());\n    std::size_t bundled = a.size() / k\
    \ * k;\n    U cost = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n    \
    \    if (i >= bundled || i % k < k - free_count)\n            cost += a[i];\n\
    \    return cost;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CheapestFreeBundles.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CheapestFreeBundles.hpp
layout: document
title: "\u6307\u5B9A\u30B5\u30A4\u30BA\u306E\u30B0\u30EB\u30FC\u30D7\u306E\u6700\u5C0F\
  \ F \u8981\u7D20\u3092\u7121\u6599\u306B\u3059\u308B\u7DCF\u8CBB\u7528\u6700\u5C0F\
  \u5316"
---

$K$ 品で 1 グループを作ると、そのうち安い方から $F$ 個が無料になる。グループ外は定価で買う。 全品の最小合計金額を求める。

## API

名前空間は `eez::daily`。`minimum_bundle_receipt(prices,k,free_count)`。$K>0$、$0\le F\le K$。違反は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CheapestFreeBundles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_bundle_receipt(A{1,2,3,4,5},3,1)==12);
}
~~~

## 正当性と計算量

価格上位 $t$ 品だけを見ると、その中で無料にできる個数は $\lfloor t/K\rfloor F+\max(0,t\bmod K-(K-F))$ 以下。無料品を得る各グループで、より高い有料品 $K-F$ 個を先に確保する必要があるため。また無料品数は全体で $F\lfloor N/K\rfloor$ 以下。価格を降順に $K$ 個ずつまとめると、この 2 上界の小さい方を各 $t$ について同時に達成する。未完成グループでは割引なし。各価格しきい値で無料個数を最大化するので割引総額も最大。

品数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
