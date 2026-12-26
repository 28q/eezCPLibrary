---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_02.cpp
    title: tests/sequence_transforms/range2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DeletedComponentSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeletedComponentSums.hpp
  bundledCode: "#line 2 \"daily/algorithm/DeletedComponentSums.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeletedComponentSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeletedComponentSums.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Remove all positions once in order. Return max(0, sum of any full surviving\
    \ component).\ninline std::vector<std::int64_t> deleted_component_sums(const std::vector<int>\
    \ &a,\n                                                        const std::vector<int>\
    \ &order) {\n  if (a.size() != order.size()) {\n    throw std::invalid_argument(\"\
    invalid deletion count\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  std::vector<int> left(n), right(n), on(n);\n\
    \  std::vector<std::int64_t> sum(n), ans(n);\n  std::multiset<std::int64_t> cur;\n\
    \  for (int t = n - 1; t >= 0; --t) {\n    const int i = order[t];\n    if (i\
    \ < 0 || i >= n || on[i]) {\n      throw std::invalid_argument(\"order must be\
    \ a permutation\");\n    }\n    ans[t] = cur.empty() ? 0 : std::max<std::int64_t>(0,\
    \ *cur.rbegin());\n    int l = i, r = i;\n    std::int64_t s = a[i];\n    if (i\
    \ && on[i - 1]) {\n      l = left[i - 1];\n      s += sum[l];\n      cur.erase(cur.find(sum[l]));\n\
    \    }\n    if (i + 1 < n && on[i + 1]) {\n      r = right[i + 1];\n      s +=\
    \ sum[r];\n      cur.erase(cur.find(sum[r]));\n    }\n    on[i] = 1;\n    left[r]\
    \ = l;\n    right[l] = r;\n    sum[l] = s;\n    sum[r] = s;\n    cur.insert(s);\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeletedComponentSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeletedComponentSums.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// Remove all positions once in order. Return max(0, sum of any full surviving\
    \ component).\ninline std::vector<std::int64_t> deleted_component_sums(const std::vector<int>\
    \ &a,\n                                                        const std::vector<int>\
    \ &order) {\n  if (a.size() != order.size()) {\n    throw std::invalid_argument(\"\
    invalid deletion count\");\n  }\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many values\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  std::vector<int> left(n), right(n), on(n);\n\
    \  std::vector<std::int64_t> sum(n), ans(n);\n  std::multiset<std::int64_t> cur;\n\
    \  for (int t = n - 1; t >= 0; --t) {\n    const int i = order[t];\n    if (i\
    \ < 0 || i >= n || on[i]) {\n      throw std::invalid_argument(\"order must be\
    \ a permutation\");\n    }\n    ans[t] = cur.empty() ? 0 : std::max<std::int64_t>(0,\
    \ *cur.rbegin());\n    int l = i, r = i;\n    std::int64_t s = a[i];\n    if (i\
    \ && on[i - 1]) {\n      l = left[i - 1];\n      s += sum[l];\n      cur.erase(cur.find(sum[l]));\n\
    \    }\n    if (i + 1 < n && on[i + 1]) {\n      r = right[i + 1];\n      s +=\
    \ sum[r];\n      cur.erase(cur.find(sum[r]));\n    }\n    on[i] = 1;\n    left[r]\
    \ = l;\n    right[l] = r;\n    sum[l] = s;\n    sum[r] = s;\n    cur.insert(s);\n\
    \  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DeletedComponentSums.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DeletedComponentSums.hpp
layout: document
title: "\u70B9\u3092\u9806\u306B\u6D88\u3057\u305F\u3042\u3068\u306B\u6B8B\u308B\u9023\
  \u7D50\u533A\u9593\u306E\u6700\u5927\u7DCF\u548C\u3092\u6C42\u3081\u308B"
---

各点を与えられた順に取り除き、穴をまたがない極大な残存区間全体の和の最大値を毎回求める。

## API

`eez::daily::deleted_component_sums(a,order)`

各削除後の最大成分和（0との大きい方）。 負値も可。部分区間でなく極大成分を評価する。削除順は0始まりの置換。不正なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DeletedComponentSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=deleted_component_sums({3,-8,4},{1,0,2});
    assert(x==std::vector<std::int64_t>({4,4,0}));
}
~~~

## 成立する理由

逆順に一点を復活させると左右にある高々二つの成分と結合する。成分の両端に対端と総和を記録すれば、結合対象の取得は定数時間。古い和を多重集合から消すので、負値のため結合後の最大値が下がっても正しい。

**関連問題：** [LC2382](https://leetcode.com/problems/maximum-segment-sum-after-removals/)
