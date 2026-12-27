---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSessionAttendanceSplit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSessionAttendanceSplit.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoSessionAttendanceSplit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSessionAttendanceSplit.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct TwoSessionAttendance\
    \ {\n    std::size_t first, second;\n    std::vector<std::size_t> assigned;\n\
    };\ninline std::optional<TwoSessionAttendance>\ntwo_session_attendance_split(std::span<const\
    \ std::vector<std::uint8_t>> a, std::size_t days, std::size_t k) {\n    if (k\
    \ > a.size() || days > 1000)\n        throw std::out_of_range(\"attendance limits\"\
    );\n    for (const auto &r : a) {\n        if (r.size() != days)\n           \
    \ throw std::invalid_argument(\"ragged attendance\");\n        for (auto x : r)\n\
    \            if (x > 1)\n                throw std::invalid_argument(\"nonbinary\
    \ attendance\");\n    }\n    for (std::size_t i = 0; i < days; ++i)\n        for\
    \ (std::size_t j = 0; j < days; ++j)\n            if (i != j) {\n            \
    \    std::size_t one = 0, two = 0;\n                bool ok = true;\n        \
    \        for (const auto &r : a) {\n                    if (!r[i] && !r[j]) {\n\
    \                        ok = false;\n                        break;\n       \
    \             }\n                    one += !r[j];\n                    two +=\
    \ !r[i];\n                }\n                if (ok && one <= k && two <= a.size()\
    \ - k) {\n                    TwoSessionAttendance z{i, j, {}};\n            \
    \        auto extra = k - one;\n                    for (const auto &r : a) {\n\
    \                        if (!r[j])\n                            z.assigned.push_back(i);\n\
    \                        else if (r[i] && extra) {\n                         \
    \   --extra;\n                            z.assigned.push_back(i);\n         \
    \               } else\n                            z.assigned.push_back(j);\n\
    \                    }\n                    return z;\n                }\n   \
    \         }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSessionAttendanceSplit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSessionAttendanceSplit.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct TwoSessionAttendance\
    \ {\n    std::size_t first, second;\n    std::vector<std::size_t> assigned;\n\
    };\ninline std::optional<TwoSessionAttendance>\ntwo_session_attendance_split(std::span<const\
    \ std::vector<std::uint8_t>> a, std::size_t days, std::size_t k) {\n    if (k\
    \ > a.size() || days > 1000)\n        throw std::out_of_range(\"attendance limits\"\
    );\n    for (const auto &r : a) {\n        if (r.size() != days)\n           \
    \ throw std::invalid_argument(\"ragged attendance\");\n        for (auto x : r)\n\
    \            if (x > 1)\n                throw std::invalid_argument(\"nonbinary\
    \ attendance\");\n    }\n    for (std::size_t i = 0; i < days; ++i)\n        for\
    \ (std::size_t j = 0; j < days; ++j)\n            if (i != j) {\n            \
    \    std::size_t one = 0, two = 0;\n                bool ok = true;\n        \
    \        for (const auto &r : a) {\n                    if (!r[i] && !r[j]) {\n\
    \                        ok = false;\n                        break;\n       \
    \             }\n                    one += !r[j];\n                    two +=\
    \ !r[i];\n                }\n                if (ok && one <= k && two <= a.size()\
    \ - k) {\n                    TwoSessionAttendance z{i, j, {}};\n            \
    \        auto extra = k - one;\n                    for (const auto &r : a) {\n\
    \                        if (!r[j])\n                            z.assigned.push_back(i);\n\
    \                        else if (r[i] && extra) {\n                         \
    \   --extra;\n                            z.assigned.push_back(i);\n         \
    \               } else\n                            z.assigned.push_back(j);\n\
    \                    }\n                    return z;\n                }\n   \
    \         }\n    return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoSessionAttendanceSplit.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoSessionAttendanceSplit.hpp
layout: document
title: "\u4E8C\u3064\u306E\u65E5\u7A0B\u3092\u9078\u3073\u3001\u53C2\u52A0\u53EF\u80FD\
  \u65E5\u3068\u524D\u534A\u306E\u5B9A\u54E1\u3092\u5B88\u3063\u3066\u5168\u54E1\u3092\
  \u632F\u308A\u5206\u3051\u308B"
---

参加者ごとの日程別の出席可否が与えられる。異なる二日程を選び、第一の日にはちょうど $K$ 人、第二には残りの全員を割り当てる。 全員が出席できる二日程と各参加者の出席日を返す。無理なら解なし。

## API

`two_session_attendance_split(availability,days,k)`。各人の可否は0/1列。日数は最大1000。空参加者も許し、不正な表や定員は例外。

~~~cpp
#include "daily/algorithm/TwoSessionAttendanceSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint8_t>> a{ {1,0,0},{0,1,0},{1,1,1} }; auto z=two_session_attendance_split(a,3,2); assert(z && z->assigned.size()==3);
}
~~~

## 正当性と計算量

二日程を固定すると、片方しか出られない人の先は強制で、両方可能な人だけを自由に配れる。どちらにも出られない人がなく、強制先ごとの人数がそれぞれの定員以下であれば、この条件だけで十分。全ての順序付き日程組を調べる。

参加者 $N$、日程 $D$ として時間 $O(D^2(N+1))$、出力込み空間 $O(N)$。
