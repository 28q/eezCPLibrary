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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleCoinInventory.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleCoinInventory.hpp
  bundledCode: "#line 2 \"daily/algorithm/DivisibleCoinInventory.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleCoinInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace divisible_inventory_payment_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace divisible_inventory_payment_detail\ninline std::optional<std::vector<std::uint32_t>>\n\
    divisible_inventory_payment(std::span<const std::uint32_t> d, std::span<const\
    \ std::uint32_t> stock,\n                            std::uint64_t target) {\n\
    \    using namespace divisible_inventory_payment_detail;\n\n    check(d.size());\n\
    \    check(stock.size());\n    if (d.size() != stock.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    for (std::size_t i = 0; i < d.size(); ++i)\n        if\
    \ (!d[i] || (i && (d[i] <= d[i - 1] || d[i] % d[i - 1])))\n            throw std::invalid_argument(\"\
    denominations must form a divisibility chain\");\n    std::vector<std::uint32_t>\
    \ use(d.size());\n    for (std::size_t i = d.size(); i-- > 0;) {\n        U take\
    \ = std::min<U>(stock[i], target / d[i]);\n        use[i] = static_cast<std::uint32_t>(take);\n\
    \        target -= take * d[i];\n    }\n    if (target)\n        return std::nullopt;\n\
    \    return use;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleCoinInventory.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleCoinInventory.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace divisible_inventory_payment_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace divisible_inventory_payment_detail\ninline std::optional<std::vector<std::uint32_t>>\n\
    divisible_inventory_payment(std::span<const std::uint32_t> d, std::span<const\
    \ std::uint32_t> stock,\n                            std::uint64_t target) {\n\
    \    using namespace divisible_inventory_payment_detail;\n\n    check(d.size());\n\
    \    check(stock.size());\n    if (d.size() != stock.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    for (std::size_t i = 0; i < d.size(); ++i)\n        if\
    \ (!d[i] || (i && (d[i] <= d[i - 1] || d[i] % d[i - 1])))\n            throw std::invalid_argument(\"\
    denominations must form a divisibility chain\");\n    std::vector<std::uint32_t>\
    \ use(d.size());\n    for (std::size_t i = d.size(); i-- > 0;) {\n        U take\
    \ = std::min<U>(stock[i], target / d[i]);\n        use[i] = static_cast<std::uint32_t>(take);\n\
    \        target -= take * d[i];\n    }\n    if (target)\n        return std::nullopt;\n\
    \    return use;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DivisibleCoinInventory.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DivisibleCoinInventory.hpp
layout: document
title: "\u6574\u9664\u9396\u306E\u984D\u9762\u3092\u6301\u3064\u6709\u9650\u591A\u91CD\
  \u96C6\u5408\u3067\u6307\u5B9A\u548C\u3092\u4F5C\u308B\u6700\u5C11\u9078\u629E\u6570"
---

額面が狭義昇順で各次額面が前額面の倍数であり、各額面の在庫個数が与えられる。 指定額の支払いに使う最少枚数の内訳を求める。

## API

名前空間は `eez::daily`。`divisible_inventory_payment(denom,stock,target)`。未達なら `nullopt`。不正な額面・長さは `invalid_argument`。額面 1 は必須ではない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DivisibleCoinInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=divisible_inventory_payment(A{1,3,6},A{4,3,1},10); assert(r && (*r==std::vector<std::uint32_t>{1,1,1}));
}
~~~

## 正当性と計算量

最大額面を、目標を超えず在庫内で可能な限り使う。これより少なく使う解では、小額の支払に大額一枚分以上が含まれる。倍数列の低額硬貨を順に繰り上げると、大額ぴったりの部分集合を取り出せるため、置き換えて枚数を減らせる。同様に残額を下位の額面で処理する。

額面数 $D$ として時間 $O(D)$、出力以外の空間 $O(1)$。
