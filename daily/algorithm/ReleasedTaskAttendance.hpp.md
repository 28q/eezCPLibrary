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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTaskAttendance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReleasedTaskAttendance.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReleasedTaskAttendance.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTaskAttendance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::optional<unsigned> released_task_attendance(unsigned\
    \ days, std::uint64_t goal,\n                                                \
    \        std::uint32_t lesson, std::uint32_t task,\n                         \
    \                               std::uint32_t period = 7, std::uint32_t slots\
    \ = 2) {\n    using U = std::uint64_t;\n    if (days > 1000000000 || !period)\n\
    \        throw std::out_of_range(\"days or period\");\n    U unlocked = days ?\
    \ 1 + (days - 1) / period : 0;\n    auto enough = [&](U d) { return d * lesson\
    \ + std::min(unlocked, d * slots) * task >= goal; };\n    if (!enough(days))\n\
    \        return std::nullopt;\n    unsigned l = 0, r = days;\n    while (l < r)\
    \ {\n        auto m = l + (r - l) / 2;\n        if (enough(m))\n            r\
    \ = m;\n        else\n            l = m + 1;\n    }\n    return l;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReleasedTaskAttendance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTaskAttendance.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::optional<unsigned> released_task_attendance(unsigned\
    \ days, std::uint64_t goal,\n                                                \
    \        std::uint32_t lesson, std::uint32_t task,\n                         \
    \                               std::uint32_t period = 7, std::uint32_t slots\
    \ = 2) {\n    using U = std::uint64_t;\n    if (days > 1000000000 || !period)\n\
    \        throw std::out_of_range(\"days or period\");\n    U unlocked = days ?\
    \ 1 + (days - 1) / period : 0;\n    auto enough = [&](U d) { return d * lesson\
    \ + std::min(unlocked, d * slots) * task >= goal; };\n    if (!enough(days))\n\
    \        return std::nullopt;\n    unsigned l = 0, r = days;\n    while (l < r)\
    \ {\n        auto m = l + (r - l) / 2;\n        if (enough(m))\n            r\
    \ = m;\n        else\n            l = m + 1;\n    }\n    return l;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReleasedTaskAttendance.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReleasedTaskAttendance.hpp
layout: document
title: "\u5468\u671F\u7684\u306B\u89E3\u7981\u3055\u308C\u308B\u8AB2\u984C\u3068\u767B\
  \u6821\u65E5\u306E\u5F97\u70B9\u304B\u3089\u3001\u76EE\u6A19\u306B\u5FC5\u8981\u306A\
  \u6700\u5C11\u65E5\u6570\u3092\u6C42\u3081\u308B"
---

日数 $N$。第1日から一定間隔で課題が一つ解禁され、以後の日まで繰り越せる。出席した日は授業点を得て、未完課題を一日上限まで提出できる。 指定得点に達する最少出席日数を返す。到達不能なら解なし。

## API

`released_task_attendance(days,goal,lesson,task,period=7,slots=2)`。日数10億以下、点と期間・一日上限は非負32ビット、期間は正。

~~~cpp
#include "daily/algorithm/ReleasedTaskAttendance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(released_task_attendance(14,21,1,10)==1);
}
~~~

## 正当性と計算量

固定した出席日数なら全て後ろに寄せても使える課題は減らない。最後の $d$ 日は、全解禁数 $R$ と $d$ 日の提出枠の小さい方を消化できる。毎日の新規解禁は一件以下なので、枠が正なら期限間際の未解禁による枠不足が生じない。得点閾値を初めて満たす日数を二分探索する。

時間 $O(\log(N+2))$、空間 $O(1)$。
