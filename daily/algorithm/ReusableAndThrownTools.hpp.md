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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableAndThrownTools.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableAndThrownTools.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReusableAndThrownTools.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableAndThrownTools.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_swing_throw_attacks_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_swing_throw_attacks_detail\ninline std::optional<std::uint64_t>\
    \ minimum_swing_throw_attacks(std::span<const std::uint32_t> a,\n            \
    \                                                    std::span<const std::uint32_t>\
    \ b,\n                                                                std::uint64_t\
    \ hp) {\n    using namespace minimum_swing_throw_attacks_detail;\n\n    check(a.size());\n\
    \    check(b.size());\n    if (a.size() != b.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    if (!hp)\n        return 0;\n    U swing = a.empty()\
    \ ? 0 : *std::max_element(a.begin(), a.end()), hits = 0;\n    std::vector<std::uint32_t>\
    \ t(b.begin(), b.end());\n    std::sort(t.rbegin(), t.rend());\n    for (U x :\
    \ t) {\n        if (x <= swing)\n            break;\n        ++hits;\n       \
    \ if (x >= hp)\n            return hits;\n        hp -= x;\n    }\n    if (!swing)\n\
    \        return std::nullopt;\n    return hits + hp / swing + (hp % swing != 0);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableAndThrownTools.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableAndThrownTools.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_swing_throw_attacks_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_swing_throw_attacks_detail\ninline std::optional<std::uint64_t>\
    \ minimum_swing_throw_attacks(std::span<const std::uint32_t> a,\n            \
    \                                                    std::span<const std::uint32_t>\
    \ b,\n                                                                std::uint64_t\
    \ hp) {\n    using namespace minimum_swing_throw_attacks_detail;\n\n    check(a.size());\n\
    \    check(b.size());\n    if (a.size() != b.size())\n        throw std::invalid_argument(\"\
    length mismatch\");\n    if (!hp)\n        return 0;\n    U swing = a.empty()\
    \ ? 0 : *std::max_element(a.begin(), a.end()), hits = 0;\n    std::vector<std::uint32_t>\
    \ t(b.begin(), b.end());\n    std::sort(t.rbegin(), t.rend());\n    for (U x :\
    \ t) {\n        if (x <= swing)\n            break;\n        ++hits;\n       \
    \ if (x >= hp)\n            return hits;\n        hp -= x;\n    }\n    if (!swing)\n\
    \        return std::nullopt;\n    return hits + hp / swing + (hp % swing != 0);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReusableAndThrownTools.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReusableAndThrownTools.hpp
layout: document
title: "\u53CD\u5FA9\u53EF\u80FD\u306A\u6E1B\u7B97\u3068\u4E00\u56DE\u9650\u308A\u306E\
  \u6E1B\u7B97\u306B\u3088\u308B\u6700\u5C11\u64CD\u4F5C\u6570"
---

各道具は何回でも振れて、投げると一度だけ大きなダメージを与え失われる。HP を 0 以下にする。 必要な最少攻撃数を求める。

## API

名前空間は `eez::daily`。`minimum_swing_throw_attacks(swing,throw_damage,hp)`。2 配列は同じ長さ、HP は 64 bit。不可能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ReusableAndThrownTools.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_swing_throw_attacks(A{3,5},A{8,10},23)==3);
}
~~~

## 正当性と計算量

最強の通常打撃を $s$ と置く。$s$ 以下の投擲は打撃より有利にならない。より強い投擲は強い順に使い、残りを通常打撃で埋めれば、各手数で達成できる総ダメージが最大。最強打撃の道具を投げる場合は、その投擲を打撃の後に実行すればよい。

道具数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
