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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumParcelGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualSumParcelGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualSumParcelGroups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumParcelGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace equal_sum_parcel_groups_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace equal_sum_parcel_groups_detail\ninline bool equal_sum_parcel_groups(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    using namespace equal_sum_parcel_groups_detail;\n\
    \n    check(a.size());\n    if (a.size() > 22)\n        throw std::length_error(\"\
    at most 22 items\");\n    if (!k)\n        return a.empty();\n    if (k > a.size())\n\
    \        return false;\n    U s = 0;\n    for (auto x : a)\n        s += x;\n\
    \    if (s % k)\n        return false;\n    U t = s / k;\n    if (!t)\n      \
    \  return true;\n    const unsigned full = (1u << a.size()) - 1;\n    const U\
    \ bad = std::numeric_limits<U>::max();\n    std::vector<U> rem(full + 1, bad);\n\
    \    rem[0] = 0;\n    for (unsigned m = 0; m < full; ++m)\n        if (rem[m]\
    \ != bad)\n            for (unsigned j = 0; j < a.size(); ++j)\n             \
    \   if (!(m >> j & 1) && rem[m] + a[j] <= t) {\n                    U x = rem[m]\
    \ + a[j];\n                    rem[m | 1u << j] = (x == t ? 0 : x);\n        \
    \        }\n    return rem[full] != bad;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualSumParcelGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumParcelGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace equal_sum_parcel_groups_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace equal_sum_parcel_groups_detail\ninline bool equal_sum_parcel_groups(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    using namespace equal_sum_parcel_groups_detail;\n\
    \n    check(a.size());\n    if (a.size() > 22)\n        throw std::length_error(\"\
    at most 22 items\");\n    if (!k)\n        return a.empty();\n    if (k > a.size())\n\
    \        return false;\n    U s = 0;\n    for (auto x : a)\n        s += x;\n\
    \    if (s % k)\n        return false;\n    U t = s / k;\n    if (!t)\n      \
    \  return true;\n    const unsigned full = (1u << a.size()) - 1;\n    const U\
    \ bad = std::numeric_limits<U>::max();\n    std::vector<U> rem(full + 1, bad);\n\
    \    rem[0] = 0;\n    for (unsigned m = 0; m < full; ++m)\n        if (rem[m]\
    \ != bad)\n            for (unsigned j = 0; j < a.size(); ++j)\n             \
    \   if (!(m >> j & 1) && rem[m] + a[j] <= t) {\n                    U x = rem[m]\
    \ + a[j];\n                    rem[m | 1u << j] = (x == t ? 0 : x);\n        \
    \        }\n    return rem[full] != bad;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualSumParcelGroups.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualSumParcelGroups.hpp
layout: document
title: "\u5206\u5272\u4E0D\u53EF\u306E\u8377\u7269\u3092\u540C\u3058\u5408\u8A08\u306E\
  \ K \u888B\u306B\u5206\u3051\u308B"
---

非負整数の荷物を全て、ちょうど $K$ 個の非空袋に分け、全袋の合計を等しくする。 可能かを判定する。

## API

名前空間は `eez::daily`。`equal_sum_parcel_groups(weights,k)`。$K=0$ は空入力のみ可。要素数が 22 を超えると `length_error`（ビットマスク DP の上限）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EqualSumParcelGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(equal_sum_parcel_groups(A{4,3,2,3,5,2,1},4));
}
~~~

## 正当性と計算量

各袋の目標を $t$ と固定する。非負なら袋の途中の和が $t$ を超えることは許されず、ぴったり $t$ で次袋に進む。使用済み集合 $S$ で未完成袋の和は総使用量を $t$ で割った余りに決まるので、値ごとの組合せ DP ではなく 1 ビット追加で済む。$t=0$ は全要素 0 の場合で、非空条件だけ調べる。

荷物数 $N$ として時間 $O(N2^N)$、追加空間 $O(2^N)$。
