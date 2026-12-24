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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastDigitAddMeeting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDigitAddMeeting.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastDigitAddMeeting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastDigitAddMeeting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\nnamespace last_digit_add_meeting_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace last_digit_add_meeting_detail\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nlast_digit_add_meeting(std::span<const std::uint32_t> a) {\n\
    \    using namespace last_digit_add_meeting_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return std::pair<U, U>{0, 0};\n    U m = *std::max_element(a.begin(),\
    \ a.end());\n    auto steps = [](U x, U y) -> std::optional<std::uint64_t> {\n\
    \        U c = 0;\n        while (x < y) {\n            U d = x % 10;\n      \
    \      if (!d)\n                return std::nullopt;\n            if (d == 2 ||\
    \ d == 4 || d == 8 || d == 6) {\n                U jump = (y - x) / 20;\n    \
    \            if (jump) {\n                    x += 20 * jump;\n              \
    \      c += 4 * jump;\n                    continue;\n                }\n    \
    \        }\n            x += d;\n            ++c;\n        }\n        if (x !=\
    \ y)\n            return std::nullopt;\n        return c;\n    };\n    for (U\
    \ y = m; y <= m + 30; ++y) {\n        U sum = 0;\n        bool ok = true;\n  \
    \      for (U x : a) {\n            auto c = steps(x, y);\n            if (!c)\
    \ {\n                ok = false;\n                break;\n            }\n    \
    \        sum += *c;\n        }\n        if (ok)\n            return std::pair{y,\
    \ sum};\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDigitAddMeeting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastDigitAddMeeting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\nnamespace last_digit_add_meeting_detail {\nusing U =\
    \ std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace last_digit_add_meeting_detail\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nlast_digit_add_meeting(std::span<const std::uint32_t> a) {\n\
    \    using namespace last_digit_add_meeting_detail;\n\n    check(a.size());\n\
    \    if (a.empty())\n        return std::pair<U, U>{0, 0};\n    U m = *std::max_element(a.begin(),\
    \ a.end());\n    auto steps = [](U x, U y) -> std::optional<std::uint64_t> {\n\
    \        U c = 0;\n        while (x < y) {\n            U d = x % 10;\n      \
    \      if (!d)\n                return std::nullopt;\n            if (d == 2 ||\
    \ d == 4 || d == 8 || d == 6) {\n                U jump = (y - x) / 20;\n    \
    \            if (jump) {\n                    x += 20 * jump;\n              \
    \      c += 4 * jump;\n                    continue;\n                }\n    \
    \        }\n            x += d;\n            ++c;\n        }\n        if (x !=\
    \ y)\n            return std::nullopt;\n        return c;\n    };\n    for (U\
    \ y = m; y <= m + 30; ++y) {\n        U sum = 0;\n        bool ok = true;\n  \
    \      for (U x : a) {\n            auto c = steps(x, y);\n            if (!c)\
    \ {\n                ok = false;\n                break;\n            }\n    \
    \        sum += *c;\n        }\n        if (ok)\n            return std::pair{y,\
    \ sum};\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LastDigitAddMeeting.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastDigitAddMeeting.hpp
layout: document
title: "\u4E00\u306E\u4F4D\u3092\u81EA\u5206\u306B\u8DB3\u3057\u3066\u5168\u5024\u3092\
  \u305D\u308D\u3048\u308B"
---

各手で一つの整数 $x$ を $x+(x\bmod 10)$ にできる。 全要素の共通値と最少総手数、または不可能を返す。

## API

名前空間は `eez::daily`。`last_digit_add_meeting(values)`。空なら (0,0)。固定点（末尾 0）も扱う。共通値は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/LastDigitAddMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=last_digit_add_meeting(A{2,4,8}); assert(r && r->first==8 && r->second==3);
}
~~~

## 正当性と計算量

末尾 0 は停止し、5 は一手で停止する。他の末尾は高々一手で 2,4,8,6 の周期へ入る（既に周期なら 0 手）。この 4 手で値はちょうど 20 増える。初期最大値 $M$ を超え $M+10$ までに全ての周期への入口を過ぎるので、そこでまだ交点があるなら $M+30$ までに一つある。候補値を小さい順に調べ、20 刻みを一括で進める。値は固定点以外で狭義増加なので最初の共通値が最短。

要素数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
