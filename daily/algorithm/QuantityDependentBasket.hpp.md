---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuantityDependentBasket.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuantityDependentBasket.hpp
  bundledCode: "#line 2 \"daily/algorithm/QuantityDependentBasket.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/QuantityDependentBasket.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct QuantityDependentBasketPlan {\n    std::uint64_t\
    \ cost;\n    std::vector<std::size_t> items;\n};\ninline QuantityDependentBasketPlan\n\
    quantity_dependent_basket(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ a, std::uint64_t budget) {\n    using U = std::uint64_t;\n    if (a.size() >\
    \ 1000000)\n        throw std::length_error(\"basket size\");\n    std::vector<std::pair<U,\
    \ std::size_t>> prices(a.size());\n    auto fit = [&](std::size_t k) -> std::optional<U>\
    \ {\n        for (std::size_t i = 0; i < a.size(); ++i)\n            prices[i]\
    \ = {a[i].first + U(k) * a[i].second, i};\n        std::sort(prices.begin(), prices.end());\n\
    \        U spent = 0;\n        for (std::size_t i = 0; i < k; ++i) {\n       \
    \     if (prices[i].first > budget - spent)\n                return std::nullopt;\n\
    \            spent += prices[i].first;\n        }\n        return spent;\n   \
    \ };\n    std::size_t l = 0, h = a.size() + 1;\n    while (h - l > 1) {\n    \
    \    auto m = l + (h - l) / 2;\n        if (fit(m))\n            l = m;\n    \
    \    else\n            h = m;\n    }\n    QuantityDependentBasketPlan z{*fit(l),\
    \ {}};\n    for (std::size_t i = 0; i < l; ++i)\n        z.items.push_back(prices[i].second);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuantityDependentBasket.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/QuantityDependentBasket.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct QuantityDependentBasketPlan {\n    std::uint64_t\
    \ cost;\n    std::vector<std::size_t> items;\n};\ninline QuantityDependentBasketPlan\n\
    quantity_dependent_basket(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ a, std::uint64_t budget) {\n    using U = std::uint64_t;\n    if (a.size() >\
    \ 1000000)\n        throw std::length_error(\"basket size\");\n    std::vector<std::pair<U,\
    \ std::size_t>> prices(a.size());\n    auto fit = [&](std::size_t k) -> std::optional<U>\
    \ {\n        for (std::size_t i = 0; i < a.size(); ++i)\n            prices[i]\
    \ = {a[i].first + U(k) * a[i].second, i};\n        std::sort(prices.begin(), prices.end());\n\
    \        U spent = 0;\n        for (std::size_t i = 0; i < k; ++i) {\n       \
    \     if (prices[i].first > budget - spent)\n                return std::nullopt;\n\
    \            spent += prices[i].first;\n        }\n        return spent;\n   \
    \ };\n    std::size_t l = 0, h = a.size() + 1;\n    while (h - l > 1) {\n    \
    \    auto m = l + (h - l) / 2;\n        if (fit(m))\n            l = m;\n    \
    \    else\n            h = m;\n    }\n    QuantityDependentBasketPlan z{*fit(l),\
    \ {}};\n    for (std::size_t i = 0; i < l; ++i)\n        z.items.push_back(prices[i].second);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuantityDependentBasket.hpp
  requiredBy:
  - tests/multiset_expansion_22_samples.cpp
  - tests/multiset_expansion_22.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuantityDependentBasket.hpp
layout: document
title: "\u9078\u629E\u6570 k \u306B\u4F9D\u5B58\u3059\u308B\u8CBB\u7528 a_i+k b_i\
  \ \u306E\u4E88\u7B97\u5185\u6700\u5927\u90E8\u5206\u96C6\u5408"
---

各品は一つまで買え、$k$ 品買うと品 $i$ の価格は $a_i+k b_i$ になる。基礎額と上乗せ係数は非負。予算を超えない。 買える最大品数、その品数での最小代金、選んだ添字を返す。

## API

`quantity_dependent_basket(items,budget)`。両価格属性は32ビット非負、件数100万以下。費用の加算は予算残額と比較してオーバーフローを回避。

~~~cpp
#include "daily/algorithm/QuantityDependentBasket.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,1},{1,4},{3,1} }; auto z=quantity_dependent_basket(a,10); assert(z.cost==9 && z.items.size()==2);
}
~~~

## 正当性と計算量

個数を固定するとその個数での価格が安い順の購入が最適。上乗せ係数は非負なので実現可能な個数は0からの接頭辞になる。個数を二分探索し、最後の価格順から購入する品を返す。

時間 $O(N\log^2 N)$、空間 $O(N)$。
