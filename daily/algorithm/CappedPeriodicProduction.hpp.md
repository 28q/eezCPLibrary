---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedPeriodicProduction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedPeriodicProduction.hpp
  bundledCode: "#line 2 \"daily/algorithm/CappedPeriodicProduction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedPeriodicProduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace earliest_stock_completion_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace earliest_stock_completion_detail\ninline std::optional<std::uint64_t>\
    \ earliest_stock_completion(std::span<const std::uint32_t> period,\n         \
    \                                                     std::span<const std::uint32_t>\
    \ quota,\n                                                              std::uint64_t\
    \ target) {\n    using namespace earliest_stock_completion_detail;\n\n    check(period.size());\n\
    \    check(quota.size());\n    if (period.size() != quota.size())\n        throw\
    \ std::invalid_argument(\"length mismatch\");\n    U total = 0, hi = 0;\n    for\
    \ (std::size_t i = 0; i < period.size(); ++i) {\n        if (!period[i])\n   \
    \         throw std::invalid_argument(\"zero period\");\n        total += quota[i];\n\
    \        hi = std::max(hi, U(quota[i]) * period[i]);\n    }\n    if (!target)\n\
    \        return 0;\n    if (target > total)\n        return std::nullopt;\n  \
    \  U lo = 0;\n    while (lo + 1 < hi) {\n        U m = lo + (hi - lo) / 2, s =\
    \ 0;\n        for (std::size_t i = 0; i < period.size(); ++i)\n            s +=\
    \ std::min<U>(quota[i], m / period[i]);\n        if (s >= target)\n          \
    \  hi = m;\n        else\n            lo = m;\n    }\n    return hi;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedPeriodicProduction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedPeriodicProduction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace earliest_stock_completion_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace earliest_stock_completion_detail\ninline std::optional<std::uint64_t>\
    \ earliest_stock_completion(std::span<const std::uint32_t> period,\n         \
    \                                                     std::span<const std::uint32_t>\
    \ quota,\n                                                              std::uint64_t\
    \ target) {\n    using namespace earliest_stock_completion_detail;\n\n    check(period.size());\n\
    \    check(quota.size());\n    if (period.size() != quota.size())\n        throw\
    \ std::invalid_argument(\"length mismatch\");\n    U total = 0, hi = 0;\n    for\
    \ (std::size_t i = 0; i < period.size(); ++i) {\n        if (!period[i])\n   \
    \         throw std::invalid_argument(\"zero period\");\n        total += quota[i];\n\
    \        hi = std::max(hi, U(quota[i]) * period[i]);\n    }\n    if (!target)\n\
    \        return 0;\n    if (target > total)\n        return std::nullopt;\n  \
    \  U lo = 0;\n    while (lo + 1 < hi) {\n        U m = lo + (hi - lo) / 2, s =\
    \ 0;\n        for (std::size_t i = 0; i < period.size(); ++i)\n            s +=\
    \ std::min<U>(quota[i], m / period[i]);\n        if (s >= target)\n          \
    \  hi = m;\n        else\n            lo = m;\n    }\n    return hi;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedPeriodicProduction.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedPeriodicProduction.hpp
layout: document
title: "\u8907\u6570\u5468\u671F\u5217\u3068\u4F7F\u7528\u53EF\u80FD\u6570\u4E0A\u9650\
  \u3067\u76EE\u6A19\u500B\u6570\u306B\u5230\u9054\u3059\u308B\u6700\u65E9\u6642\u523B"
---

機械 $i$ は時刻 $p_i,2p_i,\ldots$ に 1 個ずつ生産し、合計 $c_i$ 個で停止する。 総在庫が $T$ に達する最初の時刻を求める。

## API

名前空間は `eez::daily`。`earliest_stock_completion(period,quota,target)`。容量不足は `nullopt`。周期 0 または配列長不一致は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CappedPeriodicProduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(earliest_stock_completion(A{2,3},A{2,4},4)==6);
}
~~~

## 正当性と計算量

時刻 $t$ までの生産数は機械ごとに $\min(c_i,\lfloor t/p_i\rfloor)$。総和が $T$ 以上かは単調で、最後の機械の完了時刻までを二分探索できる。

機械数 $N$、最終完了時刻 $H$ として時間 $O(N\log H)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
