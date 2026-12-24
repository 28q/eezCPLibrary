---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RadixPaymentChange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RadixPaymentChange.hpp
  bundledCode: "#line 2 \"daily/algorithm/RadixPaymentChange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RadixPaymentChange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_radix_coin_actions_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_radix_coin_actions_detail\n\
    inline std::uint64_t minimum_radix_coin_actions(std::span<const std::uint32_t>\
    \ digits,\n                                                std::uint32_t base)\
    \ {\n    using namespace minimum_radix_coin_actions_detail;\n\n    check(digits.size());\n\
    \    if (base < 2)\n        throw std::invalid_argument(\"base must be at least\
    \ two\");\n    U none = 0, carry = 0;\n    bool has = false;\n    for (U d : digits)\
    \ {\n        if (d >= base)\n            throw std::invalid_argument(\"invalid\
    \ digit\");\n        U a = none + d, b = none + base - d;\n        if (has) {\n\
    \            a = std::min(a, carry + d + 1);\n            b = std::min(b, carry\
    \ + base - d - 1);\n        }\n        none = a;\n        carry = b;\n       \
    \ has = true;\n    }\n    return has ? std::min(none, carry + 1) : 0;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RadixPaymentChange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RadixPaymentChange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nnamespace minimum_radix_coin_actions_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace minimum_radix_coin_actions_detail\n\
    inline std::uint64_t minimum_radix_coin_actions(std::span<const std::uint32_t>\
    \ digits,\n                                                std::uint32_t base)\
    \ {\n    using namespace minimum_radix_coin_actions_detail;\n\n    check(digits.size());\n\
    \    if (base < 2)\n        throw std::invalid_argument(\"base must be at least\
    \ two\");\n    U none = 0, carry = 0;\n    bool has = false;\n    for (U d : digits)\
    \ {\n        if (d >= base)\n            throw std::invalid_argument(\"invalid\
    \ digit\");\n        U a = none + d, b = none + base - d;\n        if (has) {\n\
    \            a = std::min(a, carry + d + 1);\n            b = std::min(b, carry\
    \ + base - d - 1);\n        }\n        none = a;\n        carry = b;\n       \
    \ has = true;\n    }\n    return has ? std::min(none, carry + 1) : 0;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RadixPaymentChange.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RadixPaymentChange.hpp
layout: document
title: "\u5404\u6841\u306E\u786C\u8CA8\u3067\u904E\u6255\u3044\u3068\u91E3\u92AD\u3082\
  \u4F7F\u3044\u679A\u6570\u3092\u6E1B\u3089\u3059"
---

基数 $b$ の累乗硬貨が無制限にあり、硬貨の支払い・釣銭受け取りのどちらも 1 枚 1 手である。 指定額を正味支払う最少枚数を求める。

## API

名前空間は `eez::daily`。`minimum_radix_coin_actions(little_endian_digits,base)`。下位桁から順に渡す。$b<2$ や $b$ 以上の桁は `invalid_argument`。先頭の高位 0 は自由。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RadixPaymentChange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_radix_coin_actions(A{9,9},10)==2);
}
~~~

## 正当性と計算量

下位桁の実効値は元桁に繰り上げ 0 または 1 を足した $v$。その桁を $v$ 枚そのまま払うか、$b-v$ 枚受け取って上位を 1 増やすかだけで足りる。同じ符号の下位硬貨 $b$ 枚は上位 1 枚と交換でき、相殺する 2 枚も最適には現れない。最上位を抜けた繰り上げは 1 枚で払う。

桁数 $D$ に対して時間 $O(D)$、追加空間 $O(1)$。
