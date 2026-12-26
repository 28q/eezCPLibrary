---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSleepSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSleepSchedule.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoundedSleepSchedule.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSleepSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSleepSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline int rounded_sleep_schedule(const\
    \ std::vector<int> &durations, int cycle, int low, int high) {\n  if (cycle <=\
    \ 0 || low < 0 || high < low || high >= cycle) {\n    throw std::invalid_argument(\"\
    invalid good time window\");\n  }\n  if (durations.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many days\");\n  }\n  std::vector<int>\
    \ cur(cycle, -1), next(cycle, -1);\n  cur[0] = 0;\n  for (int len : durations)\
    \ {\n    if (len < 1) {\n      throw std::invalid_argument(\"sleep lengths must\
    \ be positive\");\n    }\n    std::fill(next.begin(), next.end(), -1);\n    for\
    \ (int h = 0; h < cycle; ++h) {\n      if (cur[h] >= 0) {\n        for (int skip\
    \ = 0; skip <= 1; ++skip) {\n          const int t = static_cast<int>((static_cast<long\
    \ long>(h) + len - skip) % cycle);\n          next[t] = std::max(next[t], cur[h]\
    \ + int(low <= t && t <= high));\n        }\n      }\n    }\n    next.swap(cur);\n\
    \  }\n  return *std::max_element(cur.begin(), cur.end());\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSleepSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSleepSchedule.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline int rounded_sleep_schedule(const\
    \ std::vector<int> &durations, int cycle, int low, int high) {\n  if (cycle <=\
    \ 0 || low < 0 || high < low || high >= cycle) {\n    throw std::invalid_argument(\"\
    invalid good time window\");\n  }\n  if (durations.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many days\");\n  }\n  std::vector<int>\
    \ cur(cycle, -1), next(cycle, -1);\n  cur[0] = 0;\n  for (int len : durations)\
    \ {\n    if (len < 1) {\n      throw std::invalid_argument(\"sleep lengths must\
    \ be positive\");\n    }\n    std::fill(next.begin(), next.end(), -1);\n    for\
    \ (int h = 0; h < cycle; ++h) {\n      if (cur[h] >= 0) {\n        for (int skip\
    \ = 0; skip <= 1; ++skip) {\n          const int t = static_cast<int>((static_cast<long\
    \ long>(h) + len - skip) % cycle);\n          next[t] = std::max(next[t], cur[h]\
    \ + int(low <= t && t <= high));\n        }\n      }\n    }\n    next.swap(cur);\n\
    \  }\n  return *std::max_element(cur.begin(), cur.end());\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoundedSleepSchedule.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundedSleepSchedule.hpp
layout: document
title: "\u4E00\u65E5\u3092\u4E00\u5358\u4F4D\u3060\u3051\u77ED\u7E2E\u3057\u3066\u6307\
  \u5B9A\u6642\u9593\u5E2F\u306E\u5230\u7740\u65E5\u3092\u5897\u3084\u3059"
---

周期 $H$ の時計で、各日の経過時間は $a_i$ または $a_i-1$。指定された閉時間帯に一日の終わりが入る日数の最大値を求める。

## API

`eez::daily::rounded_sleep_schedule(durations,h,low,high)`

時間帯内に着く最大日数。 開始は時刻0。各日数は正。指定時間帯は一周期内の連続閉区間。範囲不正は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $N>0$ で $O(NH)$ 時間（空列の初期化は $O(H)$）・$O(H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RoundedSleepSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(rounded_sleep_schedule({2,2},4,2,2)==1);
}
~~~

## 成立する理由

その日の朝の時計の値が同じなら以後の選択肢は同じ。これまでの最多日数だけを残し、通常どおり進む場合と1単位短縮する場合へ遷移する。同日の遷移を再利用しないように配列を交互に使う。

**関連問題：** [CF1324E](https://codeforces.com/problemset/problem/1324/E)
