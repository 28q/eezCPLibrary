---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_09.cpp
    title: tests/sequence_transforms/range2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMealIntervalSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMealIntervalSchedule.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleMealIntervalSchedule.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMealIntervalSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMealIntervalSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MealVisit\
    \ {\n  int left, right, reward;\n};\nstruct SingleMealPlan {\n  std::int64_t reward;\n\
    \  std::vector<int> days;\n};\ninline SingleMealPlan single_meal_interval_schedule(int\
    \ days, const std::vector<MealVisit> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (days\
    \ < 0) {\n    throw std::invalid_argument(\"negative days\");\n  }\n  if (days\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too\
    \ many days\");\n  }\n  std::vector<std::int64_t> money(days + 1), d(days + 1);\n\
    \  std::vector<int> ends(days);\n  for (auto [l, r, v] : a) {\n    if (l < 0 ||\
    \ r > days || l >= r || v < 0) {\n      throw std::invalid_argument(\"invalid\
    \ visit\");\n    }\n    money[l] += v;\n    money[r] -= v;\n    ends[l] = std::max(ends[l],\
    \ r);\n  }\n  for (int i = 0; i < days; ++i) {\n    if (i) {\n      money[i] +=\
    \ money[i - 1];\n      ends[i] = std::max(ends[i], ends[i - 1]);\n    }\n    ends[i]\
    \ = std::max(ends[i], i + 1);\n  }\n  std::vector<bool> take(days);\n  for (int\
    \ i = days - 1; i >= 0; --i) {\n    auto yes = money[i] + d[ends[i]];\n    take[i]\
    \ = yes > d[i + 1];\n    d[i] = std::max(yes, d[i + 1]);\n  }\n  SingleMealPlan\
    \ out{d[0], {}};\n  for (int i = 0; i < days;) {\n    if (take[i]) {\n      out.days.push_back(i);\n\
    \      i = ends[i];\n    } else {\n      ++i;\n    }\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMealIntervalSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMealIntervalSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MealVisit\
    \ {\n  int left, right, reward;\n};\nstruct SingleMealPlan {\n  std::int64_t reward;\n\
    \  std::vector<int> days;\n};\ninline SingleMealPlan single_meal_interval_schedule(int\
    \ days, const std::vector<MealVisit> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (days\
    \ < 0) {\n    throw std::invalid_argument(\"negative days\");\n  }\n  if (days\
    \ > std::numeric_limits<int>::max() / 2) {\n    throw std::length_error(\"too\
    \ many days\");\n  }\n  std::vector<std::int64_t> money(days + 1), d(days + 1);\n\
    \  std::vector<int> ends(days);\n  for (auto [l, r, v] : a) {\n    if (l < 0 ||\
    \ r > days || l >= r || v < 0) {\n      throw std::invalid_argument(\"invalid\
    \ visit\");\n    }\n    money[l] += v;\n    money[r] -= v;\n    ends[l] = std::max(ends[l],\
    \ r);\n  }\n  for (int i = 0; i < days; ++i) {\n    if (i) {\n      money[i] +=\
    \ money[i - 1];\n      ends[i] = std::max(ends[i], ends[i - 1]);\n    }\n    ends[i]\
    \ = std::max(ends[i], i + 1);\n  }\n  std::vector<bool> take(days);\n  for (int\
    \ i = days - 1; i >= 0; --i) {\n    auto yes = money[i] + d[ends[i]];\n    take[i]\
    \ = yes > d[i + 1];\n    d[i] = std::max(yes, d[i + 1]);\n  }\n  SingleMealPlan\
    \ out{d[0], {}};\n  for (int i = 0; i < days;) {\n    if (take[i]) {\n      out.days.push_back(i);\n\
    \      i = ends[i];\n    } else {\n      ++i;\n    }\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleMealIntervalSchedule.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleMealIntervalSchedule.hpp
layout: document
title: "\u5404\u6765\u8A2A\u533A\u9593\u3092\u4E00\u56DE\u307E\u3067\u7D66\u990C\u3057\
  \u5408\u8A08\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
---

各対象は決まった期間に滞在し、一回だけ給餌されると報酬を得る。日を選ぶとその日に滞在中の全対象へ給餌する。同じ対象への二回給餌を禁止して報酬合計を最大にする。

## API

`eez::daily::single_meal_interval_schedule(days, visits)`

最大報酬と選ぶ日の昇順リスト。 `MealVisit{left,right,reward}` は 0 始まり半開区間、非空・非負報酬。入力域の違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 日数 $D$、対象数 $N$ に対して時間・領域 $O(D+N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SingleMealIntervalSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_meal_interval_schedule(4,{ {0,2,4},{1,3,6},{3,4,2} }); assert(p.reward==12);
}
~~~

## 成立する理由

日に $i$ を選ぶとその日の報酬は活動中の重み合計、次に選べるのは同じ日にいた対象のうち一番遅い退場日以降。$i$ を選ばない場合と比較すれば十分である。差分列で報酬、開始日ごとの最大右端の累積最大で禁止終了日を求める。

**関連問題：** [CF1932F](https://codeforces.com/problemset/problem/1932/F)
