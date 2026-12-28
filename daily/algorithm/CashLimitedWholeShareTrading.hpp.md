---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CashLimitedWholeShareTrading.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CashLimitedWholeShareTrading.hpp
  bundledCode: "#line 2 \"daily/algorithm/CashLimitedWholeShareTrading.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CashLimitedWholeShareTrading.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ cash_limited_whole_share_trading(std::span<const std::uint32_t> p, std::uint64_t\
    \ cash,\n                                                      std::uint32_t cap)\
    \ {\n    using U = std::uint64_t;\n    for (auto x : p)\n        if (!x)\n   \
    \         throw std::invalid_argument(\"zero price\");\n    for (std::size_t i\
    \ = 1; i < p.size(); ++i)\n        if (p[i] > p[i - 1]) {\n            auto g\
    \ = std::min<U>(cap, cash / p[i - 1]) * (p[i] - p[i - 1]);\n            if (g\
    \ > std::numeric_limits<U>::max() - cash)\n                throw std::overflow_error(\"\
    cash\");\n            cash += g;\n        }\n    return cash;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CashLimitedWholeShareTrading.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CashLimitedWholeShareTrading.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ cash_limited_whole_share_trading(std::span<const std::uint32_t> p, std::uint64_t\
    \ cash,\n                                                      std::uint32_t cap)\
    \ {\n    using U = std::uint64_t;\n    for (auto x : p)\n        if (!x)\n   \
    \         throw std::invalid_argument(\"zero price\");\n    for (std::size_t i\
    \ = 1; i < p.size(); ++i)\n        if (p[i] > p[i - 1]) {\n            auto g\
    \ = std::min<U>(cap, cash / p[i - 1]) * (p[i] - p[i - 1]);\n            if (g\
    \ > std::numeric_limits<U>::max() - cash)\n                throw std::overflow_error(\"\
    cash\");\n            cash += g;\n        }\n    return cash;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CashLimitedWholeShareTrading.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CashLimitedWholeShareTrading.hpp
layout: document
title: "\u65E2\u77E5\u306E\u4FA1\u683C\u5217\u3092\u6574\u6570\u500B\u305A\u3064\u58F2\
  \u8CB7\u3057\u3066\u6700\u7D42\u73FE\u91D1\u3092\u6700\u5927\u5316\u3059\u308B"
---

各日の単価が既知の一品を手数料なしで何個でも売買できる。現金も保有数も負にできず、保有上限がある。 最後に全て売却したときの最大現金を返す。

## API

`cash_limited_whole_share_trading(prices,initial,cap)`。正の32ビット価格。最終現金が64ビットを超える場合は例外。

~~~cpp
#include "daily/algorithm/CashLimitedWholeShareTrading.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{3,5,2,4};assert(cash_limited_whole_share_trading(p,5,2)==11);
}
~~~

## 正当性と計算量

今の価格で評価した資金を固定すると、翌日の価値は保有数と価格差の積だけ変わる。上昇の前だけ、買える範囲で最大に保有する。より多くの資金なら少ない資金で取れる全ての行動を真似できる。

時間 $O(N)$、空間 $O(1)$。
