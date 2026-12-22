---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_assignment_and_schedules.cpp
    title: tests/daily_assignment_and_schedules.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedTardiness.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedTardiness.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedTardiness.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedTardiness.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TardinessJob { std::uint64_t\
    \ duration, due, weight; };\nstruct WeightedTardinessResult {\n    std::uint64_t\
    \ cost;\n    std::vector<std::size_t> order;\n};\n\ninline WeightedTardinessResult\
    \ weighted_tardiness(std::span<const TardinessJob> jobs) {\n    using U = std::uint64_t;\n\
    \    constexpr auto max = std::numeric_limits<U>::max();\n    if (jobs.size()\
    \ > 20) throw std::length_error(\"weighted tardiness job count\");\n    U total\
    \ = 0;\n    for (auto j : jobs) {\n        if (j.duration > max-total) throw std::overflow_error(\"\
    weighted tardiness duration\");\n        total += j.duration;\n    }\n    const\
    \ auto count = std::size_t{1} << jobs.size();\n    std::vector<U> time(count);\n\
    \    std::vector<std::optional<U>> dp(count);\n    std::vector<std::uint8_t> last(count);\n\
    \    dp[0] = 0;\n    for (std::size_t s=1;s<count;++s) {\n        const auto bit\
    \ = s & (std::size_t{0}-s);\n        time[s] = time[s^bit] + jobs[std::countr_zero(bit)].duration;\n\
    \        for (auto t=s;t;t&=t-1) {\n            const auto i = std::countr_zero(t);\n\
    \            const auto prev = s ^ (std::size_t{1} << i);\n            if (!dp[prev])\
    \ continue;\n            const auto j = jobs[i];\n            const auto late\
    \ = time[s] > j.due ? time[s]-j.due : 0;\n            if (j.weight && late > (max-*dp[prev])/j.weight)\
    \ continue;\n            const auto cost = *dp[prev] + late*j.weight;\n      \
    \      if (!dp[s] || cost < *dp[s]) {\n                dp[s] = cost;\n       \
    \         last[s] = static_cast<std::uint8_t>(i);\n            }\n        }\n\
    \    }\n    if (!dp.back()) throw std::overflow_error(\"weighted tardiness cost\"\
    );\n    WeightedTardinessResult result{*dp.back(),{}};\n    for (auto s=count-1;s;)\
    \ {\n        const auto i = last[s];\n        result.order.push_back(i);\n   \
    \     s ^= std::size_t{1} << i;\n    }\n    std::reverse(result.order.begin(),result.order.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedTardiness.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedTardiness.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TardinessJob { std::uint64_t\
    \ duration, due, weight; };\nstruct WeightedTardinessResult {\n    std::uint64_t\
    \ cost;\n    std::vector<std::size_t> order;\n};\n\ninline WeightedTardinessResult\
    \ weighted_tardiness(std::span<const TardinessJob> jobs) {\n    using U = std::uint64_t;\n\
    \    constexpr auto max = std::numeric_limits<U>::max();\n    if (jobs.size()\
    \ > 20) throw std::length_error(\"weighted tardiness job count\");\n    U total\
    \ = 0;\n    for (auto j : jobs) {\n        if (j.duration > max-total) throw std::overflow_error(\"\
    weighted tardiness duration\");\n        total += j.duration;\n    }\n    const\
    \ auto count = std::size_t{1} << jobs.size();\n    std::vector<U> time(count);\n\
    \    std::vector<std::optional<U>> dp(count);\n    std::vector<std::uint8_t> last(count);\n\
    \    dp[0] = 0;\n    for (std::size_t s=1;s<count;++s) {\n        const auto bit\
    \ = s & (std::size_t{0}-s);\n        time[s] = time[s^bit] + jobs[std::countr_zero(bit)].duration;\n\
    \        for (auto t=s;t;t&=t-1) {\n            const auto i = std::countr_zero(t);\n\
    \            const auto prev = s ^ (std::size_t{1} << i);\n            if (!dp[prev])\
    \ continue;\n            const auto j = jobs[i];\n            const auto late\
    \ = time[s] > j.due ? time[s]-j.due : 0;\n            if (j.weight && late > (max-*dp[prev])/j.weight)\
    \ continue;\n            const auto cost = *dp[prev] + late*j.weight;\n      \
    \      if (!dp[s] || cost < *dp[s]) {\n                dp[s] = cost;\n       \
    \         last[s] = static_cast<std::uint8_t>(i);\n            }\n        }\n\
    \    }\n    if (!dp.back()) throw std::overflow_error(\"weighted tardiness cost\"\
    );\n    WeightedTardinessResult result{*dp.back(),{}};\n    for (auto s=count-1;s;)\
    \ {\n        const auto i = last[s];\n        result.order.push_back(i);\n   \
    \     s ^= std::size_t{1} << i;\n    }\n    std::reverse(result.order.begin(),result.order.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/WeightedTardiness.hpp
  requiredBy:
  - tests/daily_assignment_and_schedules.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedTardiness.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u9045\u308C\u6642\u9593\u306E\u6700\u5C0F\u5316"
---

各仕事の処理時間、締切、重みが与えられる。1台で全仕事を処理するとき、締切を超えた時間と重みの積の総和を最小にする。

## API

- `weighted_tardiness(jobs)`：各仕事は `TardinessJob{duration,due,weight}`。結果の `cost` が最小費用、`order` が元の 0-indexed 仕事番号の実施順。入力が空なら費用 $0$ と空の実施順を返す。
- 時刻 $0$ から順番に、休止・中断なしで処理する。完了時刻を $C_i$ とすると、仕事の費用は $w_i\max(0,C_i-d_i)$。

## 使用例

締切1の仕事1を先に処理する。その後に仕事0を完了すると、1だけ遅れて費用は2。

~~~cpp
#include "daily/optimization/WeightedTardiness.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const TardinessJob jobs[]{ {3,3,2}, {1,1,5}};
    const auto r = weighted_tardiness(jobs);
    assert(r.cost == 2 && r.order[0] == 1 && r.order[1] == 0);
}
~~~

## 制約（適用条件）

- 仕事数は $N\leq20$。値、全処理時間、最適費用は符号なし64ビット。上限を超える候補は除外する。全処理時間または真の最小費用が範囲外なら `std::overflow_error`、$N>20$ は `std::length_error`。処理時間 $0$、重み $0$、値 `UINT64_MAX` は有効。
- 時間 $O(N2^N)$、追加領域 $O(2^N)$。各集合の最後に処理する仕事を選ぶ部分集合 DP。
