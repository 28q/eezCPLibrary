---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBillBreaking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBillBreaking.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicBillBreaking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBillBreaking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_dyadic_bill_splits_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_dyadic_bill_splits_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_dyadic_bill_splits(std::span<const std::uint32_t> a,\n             \
    \                                                  std::uint64_t target) {\n \
    \   using namespace minimum_dyadic_bill_splits_detail;\n    check(a.size());\n\
    \    U f[65] = {}, ans = 0;\n    for (auto x : a) {\n        if (!x || (x & (x\
    \ - 1)))\n            return std::nullopt;\n        unsigned i = 0;\n        while\
    \ ((x >> i) != 1u)\n            ++i;\n        ++f[i];\n    }\n    for (unsigned\
    \ i = 0; i < 64; ++i) {\n        if ((target >> i) & 1u) {\n            unsigned\
    \ j = i;\n            while (j < 64 && !f[j])\n                ++j;\n        \
    \    if (j == 64)\n                return std::nullopt;\n            while (j\
    \ > i) {\n                --f[j];\n                --j;\n                f[j]\
    \ += 2;\n                ++ans;\n            }\n            --f[i];\n        }\n\
    \        f[i + 1] += f[i] / 2;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBillBreaking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBillBreaking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_dyadic_bill_splits_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_dyadic_bill_splits_detail\n\ninline std::optional<std::uint64_t>\
    \ minimum_dyadic_bill_splits(std::span<const std::uint32_t> a,\n             \
    \                                                  std::uint64_t target) {\n \
    \   using namespace minimum_dyadic_bill_splits_detail;\n    check(a.size());\n\
    \    U f[65] = {}, ans = 0;\n    for (auto x : a) {\n        if (!x || (x & (x\
    \ - 1)))\n            return std::nullopt;\n        unsigned i = 0;\n        while\
    \ ((x >> i) != 1u)\n            ++i;\n        ++f[i];\n    }\n    for (unsigned\
    \ i = 0; i < 64; ++i) {\n        if ((target >> i) & 1u) {\n            unsigned\
    \ j = i;\n            while (j < 64 && !f[j])\n                ++j;\n        \
    \    if (j == 64)\n                return std::nullopt;\n            while (j\
    \ > i) {\n                --f[j];\n                --j;\n                f[j]\
    \ += 2;\n                ++ans;\n            }\n            --f[i];\n        }\n\
    \        f[i + 1] += f[i] / 2;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicBillBreaking.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicBillBreaking.hpp
layout: document
title: "\u4E8C\u51AA\u984D\u9762\u3092\u534A\u5206\u306B\u4E21\u66FF\u3057\u3066\u6307\
  \u5B9A\u984D\u3092\u4F5C\u308B"
---

$1,2,4,\ldots$ の額面からなる手持ち硬貨がある。1 手で 2 以上の一枚を半額 2 枚に替える。余りは使用しなくてよい。 部分集合でちょうど指定額を支払うための最小両替数を求める。

## API

名前空間は `eez::daily`。`minimum_dyadic_bill_splits(coins,target)`。二冪でない入力や達成不能なら `nullopt`。目標額は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DyadicBillBreaking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_dyadic_bill_splits(A{8},3)==3);
}
~~~

## 正当性と計算量

下位ビットから処理し、必要な額面があれば優先して支払う。手元のより小さい硬貨 2 枚は将来の支払いについて、上の額面 1 枚と等価なので無料で繰り上げる。不足時は直近の大きい額面を分割する。いずれの解でも不足ビットまでの各レベルに 1 回ずつ分割が必要で、最も近い親を選べばその下界に一致する。

要素数 $N$、目標のビット幅 $W=64$ として時間 $O(N+W^2)$、追加空間 $O(W)$。
