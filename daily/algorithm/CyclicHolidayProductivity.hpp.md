---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicHolidayProductivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicHolidayProductivity.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicHolidayProductivity.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicHolidayProductivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicHolidayProductivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicHolidayPlan\
    \ {\n  std::int64_t production;\n  std::vector<int> holidays;\n};\ninline CyclicHolidayPlan\
    \ cyclic_holiday_productivity(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    throw std::invalid_argument(\"empty week\");\n  }\n  int n = (int)a.size();\n\
    \  std::vector<std::int64_t> gain(n + 1), dp(n + 1);\n  std::vector<int> from(n\
    \ + 1);\n  for (int g = 2; g <= n; ++g) {\n    gain[g] = gain[g - 1] + a[g / 2\
    \ - 1];\n  }\n  for (int i = 1; i <= n; ++i) {\n    dp[i] = dp[i - 1];\n    from[i]\
    \ = i - 1;\n    for (int g = 2; g <= i; ++g) {\n      if (dp[i - g] + gain[g]\
    \ > dp[i]) {\n        dp[i] = dp[i - g] + gain[g];\n        from[i] = i - g;\n\
    \      }\n    }\n  }\n  std::vector<int> h;\n  for (int i = n; i;) {\n    i =\
    \ from[i];\n    h.push_back(i);\n  }\n  std::reverse(h.begin(), h.end());\n  return\
    \ {dp[n], h};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicHolidayProductivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicHolidayProductivity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicHolidayPlan\
    \ {\n  std::int64_t production;\n  std::vector<int> holidays;\n};\ninline CyclicHolidayPlan\
    \ cyclic_holiday_productivity(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    throw std::invalid_argument(\"empty week\");\n  }\n  int n = (int)a.size();\n\
    \  std::vector<std::int64_t> gain(n + 1), dp(n + 1);\n  std::vector<int> from(n\
    \ + 1);\n  for (int g = 2; g <= n; ++g) {\n    gain[g] = gain[g - 1] + a[g / 2\
    \ - 1];\n  }\n  for (int i = 1; i <= n; ++i) {\n    dp[i] = dp[i - 1];\n    from[i]\
    \ = i - 1;\n    for (int g = 2; g <= i; ++g) {\n      if (dp[i - g] + gain[g]\
    \ > dp[i]) {\n        dp[i] = dp[i - g] + gain[g];\n        from[i] = i - g;\n\
    \      }\n    }\n  }\n  std::vector<int> h;\n  for (int i = n; i;) {\n    i =\
    \ from[i];\n    h.push_back(i);\n  }\n  std::reverse(h.begin(), h.end());\n  return\
    \ {dp[n], h};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicHolidayProductivity.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicHolidayProductivity.hpp
layout: document
title: "\u6700\u5BC4\u308A\u306E\u4F11\u65E5\u307E\u3067\u306E\u8DDD\u96E2\u3067\u6C7A\
  \u307E\u308B\u9031\u306E\u751F\u7523\u91CF\u3092\u6700\u5927\u5316"
---

円環の曜日のうち一日以上を休日にする。平日の生産量は最も近い休日までの距離 $d$ に応じて $A_d$、休日は零のとき、一週間の総生産量を最大化する。

## API

`eez::daily::cyclic_holiday_productivity(a)`

最大総量とそれを実現する休日の添字列。 長さ $N\ge1$。配列の `a[d-1]` が距離 $d$ の報酬。負の報酬も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicHolidayProductivity.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cyclic_holiday_productivity({10,10,1,1,1,1,1}); assert(p.production==50);
}
~~~

## 成立する理由

回転対称なので曜日零を休日と固定できる。休日間の距離を $g$ とすると間の平日報酬の列は左右対称であり、両端間の報酬のみで決まる。長さの総和 $N$ を満たす区切りについて最適値をDPで取り、親から休日を復元する。

**関連問題：** [ABC285E](https://atcoder.jp/contests/abc285/tasks/abc285_e)
