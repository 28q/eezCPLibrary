---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExcessBanknoteAmount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExcessBanknoteAmount.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstExcessBanknoteAmount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExcessBanknoteAmount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ExcessBanknotePlan {\n    std::uint64_t amount;\n    std::vector<std::uint64_t>\
    \ counts;\n};\ninline ExcessBanknotePlan first_excess_banknote_amount(std::span<const\
    \ std::uint64_t> coins,\n                                                    \
    \   std::uint64_t cap) {\n    using U = std::uint64_t;\n    const auto mx = std::numeric_limits<U>::max();\n\
    \    if (coins.empty() || coins.front() != 1)\n        throw std::invalid_argument(\"\
    unit coin required\");\n    for (std::size_t i = 1; i < coins.size(); ++i)\n \
    \       if (coins[i] <= coins[i - 1] || coins[i] % coins[i - 1])\n           \
    \ throw std::invalid_argument(\"non-divisible coin chain\");\n    if (cap == mx)\n\
    \        throw std::overflow_error(\"amount\");\n    U left = cap + 1;\n    ExcessBanknotePlan\
    \ z{0, std::vector<U>(coins.size())};\n    for (std::size_t i = 0; i < coins.size();\
    \ ++i) {\n        U use = i + 1 == coins.size() ? left : std::min(left, coins[i\
    \ + 1] / coins[i] - 1);\n        if (use > (mx - z.amount) / coins[i])\n     \
    \       throw std::overflow_error(\"amount\");\n        z.amount += use * coins[i];\n\
    \        z.counts[i] = use;\n        left -= use;\n    }\n    return z;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExcessBanknoteAmount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExcessBanknoteAmount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ExcessBanknotePlan {\n    std::uint64_t amount;\n    std::vector<std::uint64_t>\
    \ counts;\n};\ninline ExcessBanknotePlan first_excess_banknote_amount(std::span<const\
    \ std::uint64_t> coins,\n                                                    \
    \   std::uint64_t cap) {\n    using U = std::uint64_t;\n    const auto mx = std::numeric_limits<U>::max();\n\
    \    if (coins.empty() || coins.front() != 1)\n        throw std::invalid_argument(\"\
    unit coin required\");\n    for (std::size_t i = 1; i < coins.size(); ++i)\n \
    \       if (coins[i] <= coins[i - 1] || coins[i] % coins[i - 1])\n           \
    \ throw std::invalid_argument(\"non-divisible coin chain\");\n    if (cap == mx)\n\
    \        throw std::overflow_error(\"amount\");\n    U left = cap + 1;\n    ExcessBanknotePlan\
    \ z{0, std::vector<U>(coins.size())};\n    for (std::size_t i = 0; i < coins.size();\
    \ ++i) {\n        U use = i + 1 == coins.size() ? left : std::min(left, coins[i\
    \ + 1] / coins[i] - 1);\n        if (use > (mx - z.amount) / coins[i])\n     \
    \       throw std::overflow_error(\"amount\");\n        z.amount += use * coins[i];\n\
    \        z.counts[i] = use;\n        left -= use;\n    }\n    return z;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstExcessBanknoteAmount.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstExcessBanknoteAmount.hpp
layout: document
title: "\u5272\u308A\u5207\u308A\u9396\u306E\u984D\u9762\u3067\u3001\u6700\u5C11\u679A\
  \u6570\u304C\u6307\u5B9A\u4E0A\u9650\u3092\u521D\u3081\u3066\u8D85\u3048\u308B\u91D1\
  \u984D\u3092\u6C42\u3081\u308B"
---

最小額面1で、各額面は次の額面の約数である。各額面の紙幣を無限に使える。 支払に必要な最少枚数が上限を超える最小の正金額と、最適な額面別枚数を返す。

## API

`first_excess_banknote_amount(coins,cap)`。額面・枚数上限は非負64ビット。答えが64ビット外なら例外。

~~~cpp
#include "daily/algorithm/FirstExcessBanknoteAmount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,10,100};assert(first_excess_banknote_amount(a,13).amount==59);
}
~~~

## 正当性と計算量

小額面から見て次の額面に両替できる枚数以上は最少表現に現れない。この混合基数の桁に合計 $cap+1$ 枚を小さい桁から上限まで詰めると、同じ枚数の全表現で最小の金額となる。さらに多い枚数の表現は一枚除けばより少額になる。

額面数 $N$ に対し時間・出力空間 $O(N)$。
