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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExpiringBatchAppointments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpiringBatchAppointments.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExpiringBatchAppointments.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpiringBatchAppointments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExpiringBatchAppointments.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct AppointmentBatch\
    \ {\n  int left, right;\n  std::int64_t opened;\n};\ninline std::vector<AppointmentBatch>\n\
    expiring_batch_appointments(const std::vector<int> &a, int capacity, int lifetime,\
    \ int wait) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (capacity\
    \ <= 0 || lifetime < 0 || wait < 0 || !std::is_sorted(a.begin(), a.end())) {\n\
    \    throw std::invalid_argument(\"invalid appointment settings\");\n  }\n  int\
    \ n = (int)a.size();\n  std::vector<AppointmentBatch> out;\n  for (int i = 0;\
    \ i < n;) {\n    std::int64_t open = std::int64_t(a[i]) + wait;\n    int j = i;\n\
    \    while (j < n && j - i < capacity && a[j] <= open + lifetime) {\n      ++j;\n\
    \    }\n    out.push_back({i, j, open});\n    i = j;\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpiringBatchAppointments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExpiringBatchAppointments.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct AppointmentBatch\
    \ {\n  int left, right;\n  std::int64_t opened;\n};\ninline std::vector<AppointmentBatch>\n\
    expiring_batch_appointments(const std::vector<int> &a, int capacity, int lifetime,\
    \ int wait) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (capacity\
    \ <= 0 || lifetime < 0 || wait < 0 || !std::is_sorted(a.begin(), a.end())) {\n\
    \    throw std::invalid_argument(\"invalid appointment settings\");\n  }\n  int\
    \ n = (int)a.size();\n  std::vector<AppointmentBatch> out;\n  for (int i = 0;\
    \ i < n;) {\n    std::int64_t open = std::int64_t(a[i]) + wait;\n    int j = i;\n\
    \    while (j < n && j - i < capacity && a[j] <= open + lifetime) {\n      ++j;\n\
    \    }\n    out.push_back({i, j, open});\n    i = j;\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExpiringBatchAppointments.hpp
  requiredBy:
  - tests/sequence_transforms/range2_15.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExpiringBatchAppointments.hpp
layout: document
title: "\u6307\u5B9A\u6642\u523B\u306E\u5217\u3092\u6700\u5927\u5F85\u3061\u6642\u9593\
  \u30FB\u6709\u52B9\u671F\u9593\u30FB\u500B\u6570\u5236\u9650\u3067\u5206\u5272\u3059\
  \u308B\u6700\u5C0F\u7FA4\u6570"
---

到着時刻の昇順列がある。各人は到着後 $W$ まで待て、一バッチは開封後 $D$ まで、最大 $K$ 人に利用できる。全員を処理する最少のバッチ数を求める。

## API

`eez::daily::expiring_batch_appointments(arrivals,capacity,lifetime,wait)`

各バッチに割り当てる連続した到着位置と開封時刻。 到着時刻は符号付き int。待ち時間・有効期間は非負、容量は正。区間は半開で、有効期限は両端含み。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ExpiringBatchAppointments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=expiring_batch_appointments({0,2,4,12},3,3,1); assert(p.size()==2 && p[0].right==3 && p[0].opened==1);
}
~~~

## 成立する理由

最初の未処理者の締切まで開封を遅らせると、その人を外さず将来の利用可能期間が最大になる。容量まで早い順に入れても、後のバッチに予定された早い人と交換して処理可能性を損なわない。

**関連問題：** [CF1804B](https://codeforces.com/contest/1804/problem/B)
