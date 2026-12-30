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
title: "\u5468\u671F H \u306E\u7D2F\u7A4D\u5024\u3092\u6307\u5B9A\u533A\u9593\u306B\
  \u53CE\u3081\u308B\u56DE\u6570\u306E\u6700\u5927\u5316"
---

増分列 a に対し、各項で a[i] または a[i]−1 を選んで累積値を法 H で計算する。各累積値が指定の閉区間に入る回数を最大化する。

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
