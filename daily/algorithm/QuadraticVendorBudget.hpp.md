---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticVendorBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadraticVendorBudget.hpp
  bundledCode: "#line 2 \"daily/algorithm/QuadraticVendorBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticVendorBudget.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct QuadraticPurchase {\n    std::uint64_t units\
    \ = 0, cost = 0;\n    std::vector<std::uint64_t> counts;\n};\ninline QuadraticPurchase\
    \ quadratic_vendor_budget(std::span<const std::uint32_t> p, std::uint64_t budget)\
    \ {\n    using U = std::uint64_t;\n    if (budget > 1000000000000000000ULL)\n\
    \        throw std::out_of_range(\"budget <=1e18\");\n    for (auto x : p)\n \
    \       if (!x)\n            throw std::invalid_argument(\"positive price\");\n\
    \    auto cost = [&](U t) {\n        U sum = 0;\n        for (auto x : p) {\n\
    \            auto k = (t / x + 1) / 2;\n            if (k && (budget - sum) /\
    \ x / k < k)\n                return budget + 1;\n            sum += U(x) * k\
    \ * k;\n        }\n        return sum;\n    };\n    U lo = 0, hi = budget + 1;\n\
    \    while (hi - lo > 1) {\n        U t = (hi + lo) / 2;\n        if (cost(t)\
    \ <= budget)\n            lo = t;\n        else\n            hi = t;\n    }\n\
    \    QuadraticPurchase z;\n    z.cost = cost(lo);\n    for (auto x : p) {\n  \
    \      U k = (lo / x + 1) / 2;\n        if ((2 * k + 1) * x == lo + 1 && budget\
    \ - z.cost >= lo + 1) {\n            z.cost += lo + 1;\n            ++k;\n   \
    \     }\n        z.units += k;\n        z.counts.push_back(k);\n    }\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadraticVendorBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticVendorBudget.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct QuadraticPurchase {\n    std::uint64_t units\
    \ = 0, cost = 0;\n    std::vector<std::uint64_t> counts;\n};\ninline QuadraticPurchase\
    \ quadratic_vendor_budget(std::span<const std::uint32_t> p, std::uint64_t budget)\
    \ {\n    using U = std::uint64_t;\n    if (budget > 1000000000000000000ULL)\n\
    \        throw std::out_of_range(\"budget <=1e18\");\n    for (auto x : p)\n \
    \       if (!x)\n            throw std::invalid_argument(\"positive price\");\n\
    \    auto cost = [&](U t) {\n        U sum = 0;\n        for (auto x : p) {\n\
    \            auto k = (t / x + 1) / 2;\n            if (k && (budget - sum) /\
    \ x / k < k)\n                return budget + 1;\n            sum += U(x) * k\
    \ * k;\n        }\n        return sum;\n    };\n    U lo = 0, hi = budget + 1;\n\
    \    while (hi - lo > 1) {\n        U t = (hi + lo) / 2;\n        if (cost(t)\
    \ <= budget)\n            lo = t;\n        else\n            hi = t;\n    }\n\
    \    QuadraticPurchase z;\n    z.cost = cost(lo);\n    for (auto x : p) {\n  \
    \      U k = (lo / x + 1) / 2;\n        if ((2 * k + 1) * x == lo + 1 && budget\
    \ - z.cost >= lo + 1) {\n            z.cost += lo + 1;\n            ++k;\n   \
    \     }\n        z.units += k;\n        z.counts.push_back(k);\n    }\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuadraticVendorBudget.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuadraticVendorBudget.hpp
layout: document
title: "\u7A2E\u985E\u3054\u3068\u306B\u4EE3\u91D1\u304C\u500B\u6570\u306E\u4E8C\u4E57\
  \u306B\u6BD4\u4F8B\u3059\u308B\u5E02\u5834\u3067\u4E88\u7B97\u5185\u306E\u7DCF\u500B\
  \u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

種類 $i$ の商品を $k$ 個買う総額は $p_i k^2$。各商品の在庫は無限で、種類別に非負整数個を買う。 予算内の最大個数、支払額、そのときの種類別の購入数を返す。

## API

`quadratic_vendor_budget(prices,budget)`。基礎価格は正の32ビット、予算は $10^{18}$ まで。買える品がない場合や空入力も許す。

~~~cpp
#include "daily/algorithm/QuadraticVendorBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{1,2}; auto z=quadratic_vendor_budget(p,7); assert(z.units==3 && z.cost==6);
}
~~~

## 正当性と計算量

同じ種類の追加一個の価格は $p_i,3p_i,5p_i,\ldots$ で増えるため、全種類を通じて安い追加購入から順に取れる。限界価格 $t$ 以下を全部買った価格で二分探索し、最後は価格 $t+1$ の同率分から予算内だけを買う。積の丸めや浮動小数の平方根は使わない。

種類数 $N$、予算 $M$ に対し時間 $O(N\log(M+2))$、空間 $O(N)$。
