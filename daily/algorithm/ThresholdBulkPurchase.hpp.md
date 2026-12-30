---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdBulkPurchase.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdBulkPurchase.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThresholdBulkPurchase.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdBulkPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_threshold_purchase_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_threshold_purchase_cost_detail\ninline std::uint64_t\
    \ minimum_threshold_purchase_cost(std::span<const std::uint32_t> q,\n        \
    \                                             std::span<const std::uint32_t> b)\
    \ {\n    using namespace minimum_threshold_purchase_cost_detail;\n\n    check(q.size());\n\
    \    check(b.size());\n    if (q.size() != b.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    std::vector<std::pair<U, U>> a;\n    U total = 0;\n \
    \   for (std::size_t i = 0; i < q.size(); ++i)\n        if (q[i]) {\n        \
    \    a.emplace_back(b[i], q[i]);\n            total += q[i];\n        }\n    std::sort(a.begin(),\
    \ a.end());\n    std::size_t l = 0, r = a.size();\n    U got = 0, extra = 0;\n\
    \    while (l < r) {\n        if (got >= a[l].first) {\n            got += a[l++].second;\n\
    \            continue;\n        }\n        U take = std::min(a[l].first - got,\
    \ a[r - 1].second);\n        got += take;\n        extra += take;\n        a[r\
    \ - 1].second -= take;\n        if (!a[r - 1].second)\n            --r;\n    }\n\
    \    if (extra > std::numeric_limits<U>::max() - total)\n        throw std::overflow_error(\"\
    cost overflow\");\n    return total + extra;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdBulkPurchase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdBulkPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_threshold_purchase_cost_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_threshold_purchase_cost_detail\ninline std::uint64_t\
    \ minimum_threshold_purchase_cost(std::span<const std::uint32_t> q,\n        \
    \                                             std::span<const std::uint32_t> b)\
    \ {\n    using namespace minimum_threshold_purchase_cost_detail;\n\n    check(q.size());\n\
    \    check(b.size());\n    if (q.size() != b.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    std::vector<std::pair<U, U>> a;\n    U total = 0;\n \
    \   for (std::size_t i = 0; i < q.size(); ++i)\n        if (q[i]) {\n        \
    \    a.emplace_back(b[i], q[i]);\n            total += q[i];\n        }\n    std::sort(a.begin(),\
    \ a.end());\n    std::size_t l = 0, r = a.size();\n    U got = 0, extra = 0;\n\
    \    while (l < r) {\n        if (got >= a[l].first) {\n            got += a[l++].second;\n\
    \            continue;\n        }\n        U take = std::min(a[l].first - got,\
    \ a[r - 1].second);\n        got += take;\n        extra += take;\n        a[r\
    \ - 1].second -= take;\n        if (!a[r - 1].second)\n            --r;\n    }\n\
    \    if (extra > std::numeric_limits<U>::max() - total)\n        throw std::overflow_error(\"\
    cost overflow\");\n    return total + extra;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdBulkPurchase.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdBulkPurchase.hpp
layout: document
title: "\u7D2F\u8A08\u9078\u629E\u6570\u95BE\u5024\u3067\u5358\u4FA1\u304C\u4E0B\u304C\
  \u308B\u5168\u8981\u7D20\u9078\u629E\u306E\u6700\u5C0F\u8CBB\u7528"
---

商品 $i$ を $q_i$ 個ずつ買う。購入済み総個数が $b_i$ に達する前は単価 2、以降は単価 1。 全在庫を買う最小総額を求める。

## API

名前空間は `eez::daily`。`minimum_threshold_purchase_cost(quantity,threshold)`。長さ不一致は `invalid_argument`。1 個ずつ購入し、値下がりの判定は購入直前。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ThresholdBulkPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_threshold_purchase_cost(A{2,2},A{0,3})==5);
}
~~~

## 正当性と計算量

既に割引の品は高くならないので即購入する。割引品がない間は何かを単価 2 で買う必要がある。このとき最大のしきい値の商品を選んでよい。別商品を早く高値で買い、より大きなしきい値の商品を後で買う順を入れ替えても、後で買う品が値下がりしにくくなることはない。昇順の左右端を使い、必要な個数だけまとめて処理する。

品種数 $D$ として時間 $O(D\log D)$、追加空間 $O(D)$。
