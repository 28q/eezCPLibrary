---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_16.cpp
    title: tests/sequence_transforms/range2_16.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndReplacementSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndReplacementSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoEndReplacementSum.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndReplacementSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndReplacementSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EndReplacementPlan {\n  std::int64_t sum;\n  int prefix_length, suffix_begin;\n\
    };\nnamespace two_end_replacement_detail {\ntemplate <class Left, class Right>\n\
    inline EndReplacementPlan optimize(const std::vector<int> &a, Left left, Right\
    \ right) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  L base = std::accumulate(a.begin(),\
    \ a.end(), L(0)), suffix = 0;\n  for (int i = 0; i < n; ++i) {\n    suffix +=\
    \ L(right(i)) - a[i];\n  }\n  L pre = 0, best_pre = 0;\n  int anchor = 0;\n  EndReplacementPlan\
    \ ans{base + suffix, 0, 0};\n  for (int r = 1; r <= n; ++r) {\n    int i = r -\
    \ 1;\n    pre += L(left(i)) - a[i];\n    suffix -= L(right(i)) - a[i];\n    if\
    \ (pre < best_pre) {\n      best_pre = pre;\n      anchor = r;\n    }\n    L c\
    \ = base + best_pre + suffix;\n    if (c < ans.sum) {\n      ans = {c, anchor,\
    \ r};\n    }\n  }\n  return ans;\n}\n} // namespace two_end_replacement_detail\n\
    inline EndReplacementPlan two_end_replacement_sum(const std::vector<int> &a,\n\
    \                                                  const std::vector<int> &l,\n\
    \                                                  const std::vector<int> &r)\
    \ {\n  if (l.size() != a.size() || r.size() != a.size()) {\n    throw std::invalid_argument(\"\
    length mismatch\");\n  }\n  return two_end_replacement_detail::optimize(\n   \
    \   a, [&](int i) { return l[i]; }, [&](int i) { return r[i]; });\n}\ninline EndReplacementPlan\
    \ two_end_replacement_sum(const std::vector<int> &a, int l, int r) {\n  return\
    \ two_end_replacement_detail::optimize(a, [&](int) { return l; }, [&](int) { return\
    \ r; });\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndReplacementSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndReplacementSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct EndReplacementPlan {\n  std::int64_t sum;\n  int prefix_length, suffix_begin;\n\
    };\nnamespace two_end_replacement_detail {\ntemplate <class Left, class Right>\n\
    inline EndReplacementPlan optimize(const std::vector<int> &a, Left left, Right\
    \ right) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  L base = std::accumulate(a.begin(),\
    \ a.end(), L(0)), suffix = 0;\n  for (int i = 0; i < n; ++i) {\n    suffix +=\
    \ L(right(i)) - a[i];\n  }\n  L pre = 0, best_pre = 0;\n  int anchor = 0;\n  EndReplacementPlan\
    \ ans{base + suffix, 0, 0};\n  for (int r = 1; r <= n; ++r) {\n    int i = r -\
    \ 1;\n    pre += L(left(i)) - a[i];\n    suffix -= L(right(i)) - a[i];\n    if\
    \ (pre < best_pre) {\n      best_pre = pre;\n      anchor = r;\n    }\n    L c\
    \ = base + best_pre + suffix;\n    if (c < ans.sum) {\n      ans = {c, anchor,\
    \ r};\n    }\n  }\n  return ans;\n}\n} // namespace two_end_replacement_detail\n\
    inline EndReplacementPlan two_end_replacement_sum(const std::vector<int> &a,\n\
    \                                                  const std::vector<int> &l,\n\
    \                                                  const std::vector<int> &r)\
    \ {\n  if (l.size() != a.size() || r.size() != a.size()) {\n    throw std::invalid_argument(\"\
    length mismatch\");\n  }\n  return two_end_replacement_detail::optimize(\n   \
    \   a, [&](int i) { return l[i]; }, [&](int i) { return r[i]; });\n}\ninline EndReplacementPlan\
    \ two_end_replacement_sum(const std::vector<int> &a, int l, int r) {\n  return\
    \ two_end_replacement_detail::optimize(a, [&](int) { return l; }, [&](int) { return\
    \ r; });\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoEndReplacementSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_16.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoEndReplacementSum.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u3068\u63A5\u5C3E\u8F9E\u3092\u66F8\u304D\u63DB\u3048\u3066\
  \u5408\u8A08\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

整数列の接頭辞を左の代替列の同位置の値にし、続いて接尾辞を右の代替列で置換する。どちらも空にできるとき、最小総和を求める。

## API

`eez::daily::two_end_replacement_sum(a,left,right)`

最小和と、置き換える接頭辞の長さ・接尾辞の開始位置。定数値での一括置換にも対応。 左・右は元と同長の整数列またはそれぞれ単一の int。戻る区間は重ならない一例。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、代替列版は $O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndReplacementSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_end_replacement_sum({5,9,1},2,0); assert(p.sum==0 && p.suffix_begin==0);
}
~~~

## 成立する理由

両区間が重なっても後の接尾辞が上書きするので、接頭辞を重なりの直前で止めてよい。接尾辞の開始位置を固定すると、左側での最小の接頭辞変更額を累積最小値として維持できる。

**関連問題：** [ABC263D](https://atcoder.jp/contests/abc263/tasks/abc263_d)
