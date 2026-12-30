---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_10.cpp
    title: tests/sequence_transforms/range2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDistrictPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDistrictPartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/MajorityDistrictPartition.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDistrictPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDistrictPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct MajorityDistrictPlan {\n  int failed;\n  std::vector<int>\
    \ ends;\n};\ninline MajorityDistrictPlan majority_district_partition(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"positive width required\");\n  }\n \
    \ int n = static_cast<int>(a.size());\n  std::vector<std::int64_t> pref(n + 1);\n\
    \  std::vector<int> d(n + 1), parent(n + 1);\n  using E = std::tuple<int, std::int64_t,\
    \ int>;\n  std::set<E> set{{0, 0, 0}};\n  for (int i = 1; i <= n; ++i) {\n   \
    \ pref[i] = pref[i - 1] + a[i - 1];\n    int gone = i - k - 1;\n    if (gone >=\
    \ 0) {\n      set.erase({d[gone], pref[gone], gone});\n    }\n    auto [cost,\
    \ s, j] = *set.begin();\n    d[i] = cost + (pref[i] <= s);\n    parent[i] = j;\n\
    \    set.emplace(d[i], pref[i], i);\n  }\n  std::vector<int> ends;\n  for (int\
    \ i = n; i; i = parent[i]) {\n    ends.push_back(i);\n  }\n  std::reverse(ends.begin(),\
    \ ends.end());\n  return {d[n], ends};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDistrictPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDistrictPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct MajorityDistrictPlan {\n  int failed;\n  std::vector<int>\
    \ ends;\n};\ninline MajorityDistrictPlan majority_district_partition(const std::vector<int>\
    \ &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"positive width required\");\n  }\n \
    \ int n = static_cast<int>(a.size());\n  std::vector<std::int64_t> pref(n + 1);\n\
    \  std::vector<int> d(n + 1), parent(n + 1);\n  using E = std::tuple<int, std::int64_t,\
    \ int>;\n  std::set<E> set{{0, 0, 0}};\n  for (int i = 1; i <= n; ++i) {\n   \
    \ pref[i] = pref[i - 1] + a[i - 1];\n    int gone = i - k - 1;\n    if (gone >=\
    \ 0) {\n      set.erase({d[gone], pref[gone], gone});\n    }\n    auto [cost,\
    \ s, j] = *set.begin();\n    d[i] = cost + (pref[i] <= s);\n    parent[i] = j;\n\
    \    set.emplace(d[i], pref[i], i);\n  }\n  std::vector<int> ends;\n  for (int\
    \ i = n; i; i = parent[i]) {\n    ends.push_back(i);\n  }\n  std::reverse(ends.begin(),\
    \ ends.end());\n  return {d[n], ends};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MajorityDistrictPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MajorityDistrictPartition.hpp
layout: document
title: "\u9577\u3055 K \u4EE5\u4E0B\u306E\u9023\u7D9A\u5206\u5272\u3067\u533A\u9593\
  \u548C\u304C\u975E\u6B63\u306E\u533A\u9593\u6570\u3092\u6700\u5C0F\u5316"
---

整数の支持差が並ぶ列を長さ $K$ 以下の非空区間に分ける。和が正でない区間の個数を最少化する。

## API

`eez::daily::majority_district_partition(votes, k)`

不成功区間の最少個数と、分割の右端。 得票差は符号付き int。正の幅制限が必要。空列には空分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/MajorityDistrictPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=majority_district_partition({1,-1,1},3); assert(p.failed==0);
}
~~~

## 成立する理由

直前の区切り $j$ は $i-K\le j<i$。この中でそれ以前の不成功数が最小のものを考え、同点なら累積和が最小のものを選ぶ。それでも新しい区間が不成功なら、以前の不成功数が一つ多い候補はせいぜい同点である。よって二つ組の辞書順最小候補一つで足りる。

**関連問題：** [USACO 2019 January Platinum Redistricting](https://usaco.org/index.php?page=viewproblem2&cpid=900)
