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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BottleLiquidConsolidation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleLiquidConsolidation.hpp
  bundledCode: "#line 2 \"daily/algorithm/BottleLiquidConsolidation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleLiquidConsolidation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_remaining_bottles_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_remaining_bottles_detail\ninline std::pair<std::uint64_t,\
    \ std::uint64_t>\nminimum_remaining_bottles(std::span<const std::uint32_t> cap,\
    \ std::span<const std::uint32_t> water,\n                          std::size_t\
    \ volume_limit = 2000000) {\n    using namespace minimum_remaining_bottles_detail;\n\
    \n    check(cap.size());\n    check(water.size());\n    if (cap.size() != water.size())\n\
    \        throw std::invalid_argument(\"different lengths\");\n    U total = 0;\n\
    \    for (std::size_t i = 0; i < cap.size(); ++i) {\n        if (water[i] > cap[i])\n\
    \            throw std::invalid_argument(\"water exceeds capacity\");\n      \
    \  total += water[i];\n    }\n    if (total > volume_limit || total >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"liquid DP limit\");\n    U bad = std::numeric_limits<U>::max();\n\
    \    std::vector<std::pair<U, U>> dp(static_cast<std::size_t>(total) + 1, {bad,\
    \ 0});\n    dp[0] = {0, 0};\n    for (std::size_t i = 0; i < cap.size(); ++i)\n\
    \        for (U s = total + 1; s-- > 0;)\n            if (dp[s].first != bad)\
    \ {\n                U t = std::min<U>(total, s + cap[i]);\n                auto\
    \ [n, kept] = dp[s];\n                ++n;\n                kept += water[i];\n\
    \                if (n < dp[t].first || (n == dp[t].first && kept > dp[t].second))\n\
    \                    dp[t] = {n, kept};\n            }\n    return {dp[total].first,\
    \ total - dp[total].second};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleLiquidConsolidation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BottleLiquidConsolidation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_remaining_bottles_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_remaining_bottles_detail\ninline std::pair<std::uint64_t,\
    \ std::uint64_t>\nminimum_remaining_bottles(std::span<const std::uint32_t> cap,\
    \ std::span<const std::uint32_t> water,\n                          std::size_t\
    \ volume_limit = 2000000) {\n    using namespace minimum_remaining_bottles_detail;\n\
    \n    check(cap.size());\n    check(water.size());\n    if (cap.size() != water.size())\n\
    \        throw std::invalid_argument(\"different lengths\");\n    U total = 0;\n\
    \    for (std::size_t i = 0; i < cap.size(); ++i) {\n        if (water[i] > cap[i])\n\
    \            throw std::invalid_argument(\"water exceeds capacity\");\n      \
    \  total += water[i];\n    }\n    if (total > volume_limit || total >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"liquid DP limit\");\n    U bad = std::numeric_limits<U>::max();\n\
    \    std::vector<std::pair<U, U>> dp(static_cast<std::size_t>(total) + 1, {bad,\
    \ 0});\n    dp[0] = {0, 0};\n    for (std::size_t i = 0; i < cap.size(); ++i)\n\
    \        for (U s = total + 1; s-- > 0;)\n            if (dp[s].first != bad)\
    \ {\n                U t = std::min<U>(total, s + cap[i]);\n                auto\
    \ [n, kept] = dp[s];\n                ++n;\n                kept += water[i];\n\
    \                if (n < dp[t].first || (n == dp[t].first && kept > dp[t].second))\n\
    \                    dp[t] = {n, kept};\n            }\n    return {dp[total].first,\
    \ total - dp[total].second};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BottleLiquidConsolidation.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BottleLiquidConsolidation.hpp
layout: document
title: "\u5168\u91CF\u3092\u6700\u5C11\u672C\u6570\u306E\u74F6\u306B\u96C6\u3081\u3001\
  \u6CE8\u3050\u91CF\u3082\u6700\u5C0F\u306B\u3059\u308B"
---

各瓶の容量と現在量が与えられる。瓶の間で液体をこぼさず移せる。 空でない瓶数を最小化し、その中で移動した総量を最小化する。

## API

名前空間は `eez::daily`。`minimum_remaining_bottles(capacity,water,volume_limit=2000000)`。結果は個数と移動量の組。不正容量は `invalid_argument`、総量が制限を超えれば `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BottleLiquidConsolidation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto ans=minimum_remaining_bottles(A{4,5,8},A{4,2,1}); assert(ans.first==1 && ans.second==6);
}
~~~

## 正当性と計算量

最後に使う瓶集合の容量和は総量以上でなければならず、これで十分。その集合に元々入っていた液体を動かさず、外から空き容量へ直接移せるので、移動量は全量から元々残る量を引いた値。容量和を全量で打ち切った DP で、まず選択数、次に保持量を比較する。

正の総量 $S$、瓶数 $N$ として時間 $O(NS)$、追加空間 $O(S)$。総量 0 では時間 $O(N)$、追加空間 $O(1)$。
