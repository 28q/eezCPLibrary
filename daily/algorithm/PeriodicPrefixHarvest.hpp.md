---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_11.cpp
    title: tests/sequence_transforms/range2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPrefixHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPrefixHarvest.hpp
  bundledCode: "#line 2 \"daily/algorithm/PeriodicPrefixHarvest.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPrefixHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPrefixHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrefixHarvestPlan\
    \ {\n  std::int64_t score, first_day;\n};\ninline PrefixHarvestPlan periodic_prefix_harvest(const\
    \ std::vector<int> &a,\n                                                 const\
    \ std::vector<int> &widths,\n                                                \
    \ std::int64_t days) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty()\
    \ || widths.empty() || days < 0) {\n    throw std::invalid_argument(\"empty input\
    \ or negative days\");\n  }\n  int n = (int)a.size();\n  for (int w : widths)\
    \ {\n    if (w <= 0 || w > n) {\n      throw std::invalid_argument(\"invalid width\"\
    );\n    }\n  }\n  std::vector<std::int64_t> v(a.begin(), a.end());\n  PrefixHarvestPlan\
    \ best{0, 0};\n  for (std::int64_t d = 1; d <= std::min(days, 2 * std::int64_t(n)\
    \ + 1); ++d) {\n    int fixed = 0;\n    for (int i = 0; i < n; ++i) {\n      fixed\
    \ += v[i] == i + 1;\n    }\n    auto val = fixed + (days - d) / 2;\n    if (!best.first_day\
    \ || val > best.score) {\n      best = {val, d};\n    }\n    int w = widths[static_cast<std::size_t>(d\
    \ - 1) % widths.size()];\n    for (int i = 0; i < w; ++i) {\n      ++v[i];\n \
    \   }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPrefixHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPrefixHarvest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct PrefixHarvestPlan\
    \ {\n  std::int64_t score, first_day;\n};\ninline PrefixHarvestPlan periodic_prefix_harvest(const\
    \ std::vector<int> &a,\n                                                 const\
    \ std::vector<int> &widths,\n                                                \
    \ std::int64_t days) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty()\
    \ || widths.empty() || days < 0) {\n    throw std::invalid_argument(\"empty input\
    \ or negative days\");\n  }\n  int n = (int)a.size();\n  for (int w : widths)\
    \ {\n    if (w <= 0 || w > n) {\n      throw std::invalid_argument(\"invalid width\"\
    );\n    }\n  }\n  std::vector<std::int64_t> v(a.begin(), a.end());\n  PrefixHarvestPlan\
    \ best{0, 0};\n  for (std::int64_t d = 1; d <= std::min(days, 2 * std::int64_t(n)\
    \ + 1); ++d) {\n    int fixed = 0;\n    for (int i = 0; i < n; ++i) {\n      fixed\
    \ += v[i] == i + 1;\n    }\n    auto val = fixed + (days - d) / 2;\n    if (!best.first_day\
    \ || val > best.score) {\n      best = {val, d};\n    }\n    int w = widths[static_cast<std::size_t>(d\
    \ - 1) % widths.size()];\n    for (int i = 0; i < w; ++i) {\n      ++v[i];\n \
    \   }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicPrefixHarvest.hpp
  requiredBy:
  - tests/sequence_transforms/range2_11.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicPrefixHarvest.hpp
layout: document
title: "\u5468\u671F\u7684\u306A\u63A5\u982D\u8F9E\u52A0\u7B97\u304B\u56FA\u5B9A\u70B9\
  \u6570\u306E\u52A0\u7B97\u3068\u5168\u4EE3\u51650\u3092\u9078\u3076\u6700\u5927\u5F97\
  \u70B9"
---

$D$ 日間、毎日その日の指定接頭辞に一を足すか、$a_i=i+1$ の個数を得点に加えて全列を零に戻す。接頭辞長の列は周期的に繰り返す。得点の最大値を求める。

## API

`eez::daily::periodic_prefix_harvest(a,widths,days)`

最大得点と最初に全消去する日（1始まり、日数ゼロなら0）。 非空列・非空周期、接頭辞長は $1\ldots N$。日数は非負の `int64_t`。最初の収穫後は加算と収穫を交互に行えばよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(K+N\min(D,N))$ 時間、$O(N)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicPrefixHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=periodic_prefix_harvest({1,2,3},{1,3,2,3},6); assert(p.score==5 && p.first_day==1);
}
~~~

## 成立する理由

全消去後の列は非増加なので増加列 $1,2,\ldots$ との一致は高々一つ。加算一回と収穫一回で必ず一点取れる。最初の収穫で得られるのは高々 $N$ 点なので、最初の $2N+1$ 日を越えて待つことに利はない。

**関連問題：** [CF1917C](https://codeforces.com/problemset/problem/1917/C)
