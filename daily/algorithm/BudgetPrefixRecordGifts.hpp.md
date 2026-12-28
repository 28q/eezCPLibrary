---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetPrefixRecordGifts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetPrefixRecordGifts.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetPrefixRecordGifts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetPrefixRecordGifts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ budget_prefix_record_gifts(std::span<const std::uint32_t> a, unsigned k) {\n\
    \    using S = std::int64_t;\n    if (a.size() > 1000000 || k > 400)\n       \
    \ throw std::length_error(\"score domain\");\n    std::vector<std::size_t> pos(k\
    \ + 1);\n    unsigned h = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n\
    \        while (h < std::min(a[i], k))\n            pos[++h] = i;\n    std::vector<std::vector<S>>\
    \ dp(k + 1, std::vector<S>(h + 1, -1));\n    dp[0][0] = 0;\n    S best = 0;\n\
    \    for (unsigned x = 1; x <= h; ++x)\n        for (unsigned b = x; b <= k; ++b)\n\
    \            for (unsigned j = 0; j < x; ++j) {\n                auto old = dp[b\
    \ - x][j];\n                if (old < 0 || (j && pos[j] == pos[x]))\n        \
    \            continue;\n                dp[b][x] = std::max(dp[b][x], old + S(x\
    \ - j) * S(a.size() - pos[x]));\n                best = std::max(best, dp[b][x]);\n\
    \            }\n    return static_cast<std::uint64_t>(best);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetPrefixRecordGifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetPrefixRecordGifts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ budget_prefix_record_gifts(std::span<const std::uint32_t> a, unsigned k) {\n\
    \    using S = std::int64_t;\n    if (a.size() > 1000000 || k > 400)\n       \
    \ throw std::length_error(\"score domain\");\n    std::vector<std::size_t> pos(k\
    \ + 1);\n    unsigned h = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n\
    \        while (h < std::min(a[i], k))\n            pos[++h] = i;\n    std::vector<std::vector<S>>\
    \ dp(k + 1, std::vector<S>(h + 1, -1));\n    dp[0][0] = 0;\n    S best = 0;\n\
    \    for (unsigned x = 1; x <= h; ++x)\n        for (unsigned b = x; b <= k; ++b)\n\
    \            for (unsigned j = 0; j < x; ++j) {\n                auto old = dp[b\
    \ - x][j];\n                if (old < 0 || (j && pos[j] == pos[x]))\n        \
    \            continue;\n                dp[b][x] = std::max(dp[b][x], old + S(x\
    \ - j) * S(a.size() - pos[x]));\n                best = std::max(best, dp[b][x]);\n\
    \            }\n    return static_cast<std::uint64_t>(best);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetPrefixRecordGifts.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetPrefixRecordGifts.hpp
layout: document
title: "\u914D\u5E03\u4E88\u7B97\u3068\u500B\u5225\u4E0A\u9650\u3092\u5B88\u308A\u3001\
  \u5404\u6642\u70B9\u306E\u6700\u9AD8\u914D\u5E03\u6570\u306E\u7DCF\u548C\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

順に届く荷の個別上限と総予算 $K$ を与える。各位置に非負整数を配る。 全接頭辞での最大配布数の合計を最大化した値を返す。

## API

`budget_prefix_record_gifts(caps,k)`。$K\le400$、入力長100万以下。

~~~cpp
#include "daily/algorithm/BudgetPrefixRecordGifts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>c{1,0,3,0};assert(budget_prefix_record_gifts(c,4)==8);
}
~~~

## 正当性と計算量

新記録以外の配布は0でよい。高さ $h$ の初出はその高さを許す先頭位置まで前倒しできる。同じ位置になる二記録は大きい方だけでよい。直前の高さと予算から新記録に遷移し、増分に残長を掛ける。

時間 $O(N+K^3)$、空間 $O(K^2)$。
