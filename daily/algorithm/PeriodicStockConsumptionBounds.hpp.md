---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicStockConsumptionBounds.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicStockConsumptionBounds.hpp
  bundledCode: "#line 2 \"daily/algorithm/PeriodicStockConsumptionBounds.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicStockConsumptionBounds.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\nstruct StockConsumptionBounds\
    \ {\n    std::uint64_t free_use = 0, constant_use = 0;\n    std::uint32_t interval_rate\
    \ = 0;\n};\ninline StockConsumptionBounds periodic_stock_consumption_bounds(std::span<const\
    \ std::uint32_t> a) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    observation count\");\n    StockConsumptionBounds z;\n    for (std::size_t i =\
    \ 1; i < a.size(); ++i)\n        if (a[i - 1] > a[i]) {\n            auto drop\
    \ = a[i - 1] - a[i];\n            z.free_use += drop;\n            z.interval_rate\
    \ = std::max(z.interval_rate, drop);\n        }\n    for (std::size_t i = 1; i\
    \ < a.size(); ++i)\n        z.constant_use += std::min(a[i - 1], z.interval_rate);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicStockConsumptionBounds.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicStockConsumptionBounds.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\nstruct StockConsumptionBounds\
    \ {\n    std::uint64_t free_use = 0, constant_use = 0;\n    std::uint32_t interval_rate\
    \ = 0;\n};\ninline StockConsumptionBounds periodic_stock_consumption_bounds(std::span<const\
    \ std::uint32_t> a) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"\
    observation count\");\n    StockConsumptionBounds z;\n    for (std::size_t i =\
    \ 1; i < a.size(); ++i)\n        if (a[i - 1] > a[i]) {\n            auto drop\
    \ = a[i - 1] - a[i];\n            z.free_use += drop;\n            z.interval_rate\
    \ = std::max(z.interval_rate, drop);\n        }\n    for (std::size_t i = 1; i\
    \ < a.size(); ++i)\n        z.constant_use += std::min(a[i - 1], z.interval_rate);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicStockConsumptionBounds.hpp
  requiredBy:
  - tests/multiset_expansion_19.cpp
  - tests/multiset_expansion_19_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicStockConsumptionBounds.hpp
layout: document
title: "\u5B9A\u671F\u7684\u306A\u5728\u5EAB\u89B3\u6E2C\u304B\u3089\u81EA\u7531\u6D88\
  \u8CBB\u3068\u4E00\u5B9A\u901F\u5EA6\u6D88\u8CBB\u306E\u6700\u4F4E\u91CF\u3092\u8A08\
  \u7B97\u3059\u308B"
---

等時間隔の在庫数が与えられ、補充量は非負で自由である。消費は自由な場合と、在庫が正なら一定速度で減る場合の二通りを考える。 観測と両立する最小消費量を各方式について返し、後者の一区間あたりの必要速度も示す。

## API

`periodic_stock_consumption_bounds(stock)`。非負32ビットの観測列、100万件以下。観測が高々1件なら三値とも0。

~~~cpp
#include "daily/algorithm/PeriodicStockConsumptionBounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,5,15,5}; auto z=periodic_stock_consumption_bounds(a); assert(z.free_use==15 && z.constant_use==25 && z.interval_rate==10);
}
~~~

## 正当性と計算量

自由消費では各区間の正の減少分が最低量で、必要な補充を区間末に置けば達成できる。一定速度の最小値は観測減少の最大 $r$。区間初期在庫 $a_i$ から少なくとも $\min(a_i,r)$ が消費され、区間末に不足分を補充すれば全観測が成立する。

時間 $O(N)$、空間 $O(1)$。
