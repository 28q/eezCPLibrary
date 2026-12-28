---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SalaryBandMedianBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SalaryBandMedianBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/SalaryBandMedianBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SalaryBandMedianBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint32_t>\nsalary_band_median_budget(std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>> a, std::uint64_t budget) {\n    using U = std::uint64_t;\n \
    \   if (!(a.size() % 2) || a.size() > 1000000)\n        throw std::invalid_argument(\"\
    odd headcount\");\n    std::sort(a.begin(), a.end(), std::greater<>());\n    U\
    \ base = 0, lo = 0, hi = 0;\n    for (auto [l, r] : a) {\n        if (l > r)\n\
    \            throw std::invalid_argument(\"band\");\n        base += l;\n    \
    \    hi = std::max<U>(hi, r);\n    }\n    if (base > budget)\n        return std::nullopt;\n\
    \    while (lo < hi) {\n        auto m = lo + (hi - lo + 1) / 2, s = base;\n \
    \       std::size_t need = a.size() / 2 + 1;\n        for (auto [l, r] : a)\n\
    \            if (r >= m && need) {\n                s += m > l ? m - l : 0;\n\
    \                --need;\n            }\n        if (!need && s <= budget)\n \
    \           lo = m;\n        else\n            hi = m - 1;\n    }\n    return\
    \ static_cast<std::uint32_t>(lo);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SalaryBandMedianBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SalaryBandMedianBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint32_t>\nsalary_band_median_budget(std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>> a, std::uint64_t budget) {\n    using U = std::uint64_t;\n \
    \   if (!(a.size() % 2) || a.size() > 1000000)\n        throw std::invalid_argument(\"\
    odd headcount\");\n    std::sort(a.begin(), a.end(), std::greater<>());\n    U\
    \ base = 0, lo = 0, hi = 0;\n    for (auto [l, r] : a) {\n        if (l > r)\n\
    \            throw std::invalid_argument(\"band\");\n        base += l;\n    \
    \    hi = std::max<U>(hi, r);\n    }\n    if (base > budget)\n        return std::nullopt;\n\
    \    while (lo < hi) {\n        auto m = lo + (hi - lo + 1) / 2, s = base;\n \
    \       std::size_t need = a.size() / 2 + 1;\n        for (auto [l, r] : a)\n\
    \            if (r >= m && need) {\n                s += m > l ? m - l : 0;\n\
    \                --need;\n            }\n        if (!need && s <= budget)\n \
    \           lo = m;\n        else\n            hi = m - 1;\n    }\n    return\
    \ static_cast<std::uint32_t>(lo);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SalaryBandMedianBudget.hpp
  requiredBy:
  - tests/multiset_expansion_37.cpp
  - tests/multiset_expansion_37_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SalaryBandMedianBudget.hpp
layout: document
title: "\u5404\u4EBA\u306E\u7D66\u4E0E\u5E2F\u3068\u7DCF\u4E88\u7B97\u306B\u5F93\u3044\
  \u3001\u7D66\u4E0E\u306E\u4E2D\u592E\u5024\u3092\u6700\u5927\u5316\u3059\u308B"
---

奇数人それぞれに下限・上限を持つ整数を割り当てる。合計は予算以下とする。 中央値の最大値、または最低総額も払えない場合は解なしを返す。

## API

`salary_band_median_budget(bands,budget)`。各端点は非負32ビット。奇数人、100万以下。

~~~cpp
#include "daily/algorithm/SalaryBandMedianBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,7},{2,4},{5,5} };assert(salary_band_median_budget(a,10)==4);
}
~~~

## 正当性と計算量

中央値を $t$ 以上とするには半数超が $t$ 以上であることが必要十分。下限から既に達する人を数え、引き上げ可能な人のうち元の下限が大きい人から不足人数だけ上げると最小総費用。二分探索する。

時間 $O(N\log N+N\log V)$、空間 $O(N)$。$V$ は最大上限（2未満は定数扱い）。
