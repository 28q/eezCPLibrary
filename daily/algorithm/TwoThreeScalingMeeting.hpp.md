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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThreeScalingMeeting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoThreeScalingMeeting.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoThreeScalingMeeting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThreeScalingMeeting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\nnamespace multiply_two_three_meeting_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace multiply_two_three_meeting_detail\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nmultiply_two_three_meeting(std::span<const std::uint32_t> p)\
    \ {\n    using namespace multiply_two_three_meeting_detail;\n\n    check(p.size());\n\
    \    U core = 0, sa = 0, sb = 0, ma = 0, mb = 0;\n    for (U x : p) {\n      \
    \  if (!x)\n            return std::nullopt;\n        U a = 0, b = 0;\n      \
    \  while (x % 2 == 0) {\n            x /= 2;\n            ++a;\n        }\n  \
    \      while (x % 3 == 0) {\n            x /= 3;\n            ++b;\n        }\n\
    \        if (core && x != core)\n            return std::nullopt;\n        core\
    \ = x;\n        ma = std::max(ma, a);\n        mb = std::max(mb, b);\n       \
    \ sa += a;\n        sb += b;\n    }\n    U target = core ? core : 1;\n    for\
    \ (U i = 0; i < ma; ++i)\n        target *= 2;\n    for (U i = 0; i < mb; ++i)\n\
    \        target *= 3;\n    return std::pair{target, U(p.size()) * (ma + mb) -\
    \ sa - sb};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoThreeScalingMeeting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThreeScalingMeeting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\nnamespace multiply_two_three_meeting_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace multiply_two_three_meeting_detail\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nmultiply_two_three_meeting(std::span<const std::uint32_t> p)\
    \ {\n    using namespace multiply_two_three_meeting_detail;\n\n    check(p.size());\n\
    \    U core = 0, sa = 0, sb = 0, ma = 0, mb = 0;\n    for (U x : p) {\n      \
    \  if (!x)\n            return std::nullopt;\n        U a = 0, b = 0;\n      \
    \  while (x % 2 == 0) {\n            x /= 2;\n            ++a;\n        }\n  \
    \      while (x % 3 == 0) {\n            x /= 3;\n            ++b;\n        }\n\
    \        if (core && x != core)\n            return std::nullopt;\n        core\
    \ = x;\n        ma = std::max(ma, a);\n        mb = std::max(mb, b);\n       \
    \ sa += a;\n        sb += b;\n    }\n    U target = core ? core : 1;\n    for\
    \ (U i = 0; i < ma; ++i)\n        target *= 2;\n    for (U i = 0; i < mb; ++i)\n\
    \        target *= 3;\n    return std::pair{target, U(p.size()) * (ma + mb) -\
    \ sa - sb};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoThreeScalingMeeting.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoThreeScalingMeeting.hpp
layout: document
title: "2 \u500D\u307E\u305F\u306F 3 \u500D\u3057\u3066\u5168\u8981\u7D20\u3092\u540C\
  \u3058\u5024\u306B\u3059\u308B"
---

正整数の各要素を 1 手で 2 倍または 3 倍にできる。 共通値と、そこまでの総乗算回数の最小の組を求める。

## API

名前空間は `eez::daily`。`multiply_two_three_meeting(values)`。0 や達成不能なら `nullopt`。空なら共通値 1・0 手とする。共通値は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoThreeScalingMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=multiply_two_three_meeting(A{12,18}); assert(r && r->first==36 && r->second==2);
}
~~~

## 正当性と計算量

各整数から 2 と 3 の因子のみを取り切った残りは不変で、全員で一致が必要十分。共通値が持つ 2 の個数と 3 の個数は、入力での各最大個数以上が必要。両方をちょうど最大にして不足分だけ掛ければ最少である。32 bit 入力なら共通値は入力最大の二乗以下。

要素数 $N$、最大値 $M$ に対して時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
