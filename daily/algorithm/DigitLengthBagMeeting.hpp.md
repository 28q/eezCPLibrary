---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DigitLengthBagMeeting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitLengthBagMeeting.hpp
  bundledCode: "#line 2 \"daily/algorithm/DigitLengthBagMeeting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DigitLengthBagMeeting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <iterator>\n\nnamespace eez::daily {\nnamespace digit_length_meeting_cost_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace digit_length_meeting_cost_detail\n\
    inline std::optional<std::uint64_t> digit_length_meeting_cost(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \      std::span<const std::uint32_t> q) {\n    using namespace digit_length_meeting_cost_detail;\n\
    \n    check(p.size());\n    check(q.size());\n    if (p.size() != q.size())\n\
    \        return std::nullopt;\n    std::map<U, std::int64_t> d;\n    for (auto\
    \ x : p) {\n        if (!x)\n            return std::nullopt;\n        ++d[x];\n\
    \    }\n    for (auto x : q) {\n        if (!x)\n            return std::nullopt;\n\
    \        --d[x];\n    }\n    U moves = 0;\n    while (!d.empty()) {\n        auto\
    \ it = std::prev(d.end());\n        auto n = it->second;\n        U x = it->first;\n\
    \        d.erase(it);\n        if (!n || x == 1)\n            continue;\n    \
    \    U digits = 0;\n        while (x) {\n            ++digits;\n            x\
    \ /= 10;\n        }\n        moves += U(n < 0 ? -n : n);\n        d[digits] +=\
    \ n;\n    }\n    return moves;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitLengthBagMeeting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DigitLengthBagMeeting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <iterator>\n\nnamespace eez::daily {\nnamespace digit_length_meeting_cost_detail\
    \ {\nusing U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n >\
    \ std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    label or item count exceeds UINT32_MAX\");\n}\n} // namespace digit_length_meeting_cost_detail\n\
    inline std::optional<std::uint64_t> digit_length_meeting_cost(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \      std::span<const std::uint32_t> q) {\n    using namespace digit_length_meeting_cost_detail;\n\
    \n    check(p.size());\n    check(q.size());\n    if (p.size() != q.size())\n\
    \        return std::nullopt;\n    std::map<U, std::int64_t> d;\n    for (auto\
    \ x : p) {\n        if (!x)\n            return std::nullopt;\n        ++d[x];\n\
    \    }\n    for (auto x : q) {\n        if (!x)\n            return std::nullopt;\n\
    \        --d[x];\n    }\n    U moves = 0;\n    while (!d.empty()) {\n        auto\
    \ it = std::prev(d.end());\n        auto n = it->second;\n        U x = it->first;\n\
    \        d.erase(it);\n        if (!n || x == 1)\n            continue;\n    \
    \    U digits = 0;\n        while (x) {\n            ++digits;\n            x\
    \ /= 10;\n        }\n        moves += U(n < 0 ? -n : n);\n        d[digits] +=\
    \ n;\n    }\n    return moves;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DigitLengthBagMeeting.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DigitLengthBagMeeting.hpp
layout: document
title: "\u5024\u3092\u5341\u9032\u6841\u6570\u306B\u5909\u3048\u3066 2 \u888B\u3092\
  \u4E00\u81F4\u3055\u305B\u308B"
---

両袋の任意の正整数を、その十進表記の桁数に置き換えられる。 両袋が等しくなるまでの最少置換数を求める。

## API

名前空間は `eez::daily`。`digit_length_meeting_cost(p,q)`。長さ不一致、または 0 を含む場合は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DigitLengthBagMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(digit_length_meeting_cost(A{99,3},A{2,100})==2);
}
~~~

## 正当性と計算量

共通の個体はその場で対応を決めてよい。各値は、自身より小さい固有の親（桁数）へしか進めない（1 は固定点）。値を大きい順に扱えば、その場所へ来る全個体はもう確定済み。左右の差だけを親へ送るのがその辺の通過数の下界であり、両側を同時に送る必要はない。各辺の下界を同時に達成する。

総要素数 $N$、途中で現れる値の種類数 $D$ に対し、32 bit 入力では時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
