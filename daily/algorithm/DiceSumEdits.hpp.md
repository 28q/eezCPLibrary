---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSumEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSumEdits.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiceSumEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSumEdits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_dice_sum_edits_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_dice_sum_edits_detail\ninline std::optional<std::uint64_t>\
    \ minimum_dice_sum_edits(std::span<const std::uint32_t> p,\n                 \
    \                                          std::span<const std::uint32_t> q,\n\
    \                                                           std::uint32_t faces)\
    \ {\n    using namespace minimum_dice_sum_edits_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    if (!faces)\n        return std::nullopt;\n    U a\
    \ = 0, b = 0;\n    for (auto x : p) {\n        if (!x || x > faces)\n        \
    \    return std::nullopt;\n        a += x;\n    }\n    for (auto x : q) {\n  \
    \      if (!x || x > faces)\n            return std::nullopt;\n        b += x;\n\
    \    }\n    if (a > b) {\n        std::swap(p, q);\n        std::swap(a, b);\n\
    \    }\n    if (a == b)\n        return 0;\n    std::vector<std::uint32_t> gains;\n\
    \    for (auto x : p)\n        gains.push_back(faces - x);\n    for (auto x :\
    \ q)\n        gains.push_back(x - 1);\n    std::sort(gains.rbegin(), gains.rend());\n\
    \    U need = b - a, n = 0;\n    for (U x : gains) {\n        ++n;\n        if\
    \ (x >= need)\n            return n;\n        need -= x;\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiceSumEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiceSumEdits.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_dice_sum_edits_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_dice_sum_edits_detail\ninline std::optional<std::uint64_t>\
    \ minimum_dice_sum_edits(std::span<const std::uint32_t> p,\n                 \
    \                                          std::span<const std::uint32_t> q,\n\
    \                                                           std::uint32_t faces)\
    \ {\n    using namespace minimum_dice_sum_edits_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    if (!faces)\n        return std::nullopt;\n    U a\
    \ = 0, b = 0;\n    for (auto x : p) {\n        if (!x || x > faces)\n        \
    \    return std::nullopt;\n        a += x;\n    }\n    for (auto x : q) {\n  \
    \      if (!x || x > faces)\n            return std::nullopt;\n        b += x;\n\
    \    }\n    if (a > b) {\n        std::swap(p, q);\n        std::swap(a, b);\n\
    \    }\n    if (a == b)\n        return 0;\n    std::vector<std::uint32_t> gains;\n\
    \    for (auto x : p)\n        gains.push_back(faces - x);\n    for (auto x :\
    \ q)\n        gains.push_back(x - 1);\n    std::sort(gains.rbegin(), gains.rend());\n\
    \    U need = b - a, n = 0;\n    for (U x : gains) {\n        ++n;\n        if\
    \ (x >= need)\n            return n;\n        need -= x;\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiceSumEdits.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiceSumEdits.hpp
layout: document
title: "\u6574\u6570\u5217\u306E\u5024\u7F6E\u63DB\u3067\u4E8C\u591A\u91CD\u96C6\u5408\
  \u306E\u7DCF\u548C\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C11\u5909\u66F4\u6570"
---

両袋のサイコロの目は $1,\ldots,F$。各手で 1 個を任意の有効な目に変えられる。 両袋の目の和を等しくする最少変更数を求める。

## API

名前空間は `eez::daily`。`minimum_dice_sum_edits(p,q,faces)`。$F=0$、範囲外の目、または到達不能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DiceSumEdits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_dice_sum_edits(A{2,3},A{6,6},6)==2);
}
~~~

## 正当性と計算量

小さい側の $x$ の変更は差を最大 $F-x$、大きい側では $x-1$ 縮められる。各選択で 0 からその最大値までどの縮小量も実現可能。利得の降順に並べて和が初期差に達した最初の個数が必要十分。

両袋の要素数の和 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
