---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_15.cpp
    title: tests/sequence_transforms/range2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicIncreasingDayVacation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicIncreasingDayVacation.hpp
  bundledCode: "#line 2 \"daily/algorithm/CyclicIncreasingDayVacation.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicIncreasingDayVacation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicIncreasingDayVacation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicVacationPlan\
    \ {\n  std::int64_t reward;\n  int month, day;\n};\ninline CyclicVacationPlan\
    \ cyclic_increasing_day_vacation(const std::vector<int> &a,\n                \
    \                                         std::int64_t days) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  auto tri = [](L x) { return x * (x + 1) / 2; };\n  L total = 0, all = 0;\n\
    \  for (int x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive month\");\n    }\n    L add = tri(x);\n    if (all > std::numeric_limits<L>::max()\
    \ - add) {\n      throw std::overflow_error(\"cycle reward overflows\");\n   \
    \ }\n    all += add;\n    total += x;\n  }\n  if (days < 0 || days > total) {\n\
    \    throw std::invalid_argument(\"duration outside one cycle\");\n  }\n  if (!days)\
    \ {\n    return {0, -1, 0};\n  }\n  int n = (int)a.size(), left = 0;\n  L width\
    \ = 0, value = 0;\n  CyclicVacationPlan ans{-1, -1, 0};\n  for (int t = 0; t <\
    \ 2 * n; ++t) {\n    int m = t % n;\n    while (left < t && width + a[m] - a[left\
    \ % n] >= days) {\n      width -= a[left % n];\n      value -= tri(a[left % n]);\n\
    \      ++left;\n    }\n    width += a[m];\n    value += tri(a[m]);\n    if (width\
    \ >= days) {\n      L c = value - tri(width - days);\n      if (c > ans.reward)\
    \ {\n        ans = {c, m, a[m]};\n      }\n    }\n  }\n  return ans;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicIncreasingDayVacation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicIncreasingDayVacation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CyclicVacationPlan\
    \ {\n  std::int64_t reward;\n  int month, day;\n};\ninline CyclicVacationPlan\
    \ cyclic_increasing_day_vacation(const std::vector<int> &a,\n                \
    \                                         std::int64_t days) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using L = std::int64_t;\n\
    \  auto tri = [](L x) { return x * (x + 1) / 2; };\n  L total = 0, all = 0;\n\
    \  for (int x : a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"\
    nonpositive month\");\n    }\n    L add = tri(x);\n    if (all > std::numeric_limits<L>::max()\
    \ - add) {\n      throw std::overflow_error(\"cycle reward overflows\");\n   \
    \ }\n    all += add;\n    total += x;\n  }\n  if (days < 0 || days > total) {\n\
    \    throw std::invalid_argument(\"duration outside one cycle\");\n  }\n  if (!days)\
    \ {\n    return {0, -1, 0};\n  }\n  int n = (int)a.size(), left = 0;\n  L width\
    \ = 0, value = 0;\n  CyclicVacationPlan ans{-1, -1, 0};\n  for (int t = 0; t <\
    \ 2 * n; ++t) {\n    int m = t % n;\n    while (left < t && width + a[m] - a[left\
    \ % n] >= days) {\n      width -= a[left % n];\n      value -= tri(a[left % n]);\n\
    \      ++left;\n    }\n    width += a[m];\n    value += tri(a[m]);\n    if (width\
    \ >= days) {\n      L c = value - tri(width - days);\n      if (c > ans.reward)\
    \ {\n        ans = {c, m, a[m]};\n      }\n    }\n  }\n  return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CyclicIncreasingDayVacation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CyclicIncreasingDayVacation.hpp
layout: document
title: "\u9023\u7D50\u3057\u305F 1,\u2026,L_i \u306E\u5468\u671F\u5217\u304B\u3089\
  \u56FA\u5B9A\u9577\u533A\u9593\u306E\u6700\u5927\u548C"
---

長さ L[i] の等差数列 (1,2,…,L[i]) を順に連結してできる周期列から、長さ X の連続区間を選ぶ。その区間和の最大値と開始位置を求める。

## API

`eez::daily::cyclic_increasing_day_vacation(months,days)`

最大報酬と終了する月・日（0始まりの月、1始まりの日）。零日なら終了月は -1。 各月は正の日数。選ぶ日数は零以上かつ一周期以下。一周期の三角数の総和が int64_t に入らない入力は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicIncreasingDayVacation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cyclic_increasing_day_vacation({1,4},3); assert(p.reward==9 && p.month==1);
}
~~~

## 成立する理由

終点が月末でないとする。終点の日番号に一を足した値が始点以上なら、右へずらしても損をせず、始点の月が変われば始端番号は一に戻る。そうでなければ始点の日番号が終点より大きいので、左へずらすたび損をせず、始点の月が変わる前に終点が前月末に達する。従って月末で終わる最適窓がある。二周期を走査し、余分な月初分を三角数で引く。

**関連問題：** [CF1358D](https://codeforces.com/contest/1358/problem/D)
