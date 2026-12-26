---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_19.cpp
    title: tests/sequence_transforms/range2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FlattenedSubarraySumRows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlattenedSubarraySumRows.hpp
  bundledCode: "#line 2 \"daily/algorithm/FlattenedSubarraySumRows.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlattenedSubarraySumRows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FlattenedSubarraySumRows.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass FlattenedSubarraySumRows\
    \ {\n  using I = std::int64_t;\n  int n_;\n  std::vector<I> s_, h_, full_;\n \
    \ I start(I l) const { return l * n_ - l * (l - 1) / 2; }\n  I prefix(I k) const\
    \ {\n    int lo = 0, hi = n_ + 1;\n    while (hi - lo > 1) {\n      int m = lo\
    \ + (hi - lo) / 2;\n      if (start(m) <= k) {\n        lo = m;\n      } else\
    \ {\n        hi = m;\n      }\n    }\n    if (lo == n_) {\n      return full_.back();\n\
    \    }\n    int q = static_cast<int>(k - start(lo));\n    return full_[lo] + h_[lo\
    \ + q] - h_[lo] - static_cast<I>(q) * s_[lo];\n  }\n\npublic:\n  explicit FlattenedSubarraySumRows(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    I abs_bound = 0, limit = std::numeric_limits<I>::max()\
    \ / 4;\n    s_.assign(n_ + 1, 0);\n    h_ = full_ = s_;\n    for (int i = 0; i\
    \ < n_; ++i) {\n      I v = a[i], c = static_cast<I>(i + 1) * (n_ - i), mag =\
    \ v < 0 ? -v : v;\n      if (mag && c > (limit - abs_bound) / mag) {\n       \
    \ throw std::overflow_error(\"absolute contribution bound\");\n      }\n     \
    \ abs_bound += c * mag;\n      s_[i + 1] = s_[i] + v;\n      h_[i + 1] = h_[i]\
    \ + s_[i + 1];\n    }\n    I row = 0;\n    for (int i = n_ - 1; i >= 0; --i) {\n\
    \      row += static_cast<I>(n_ - i) * a[i];\n      full_[i + 1] = row;\n    }\n\
    \    for (int i = 0; i < n_; ++i) {\n      full_[i + 1] += full_[i];\n    }\n\
    \  }\n  I size() const { return start(n_); }\n  I sum(I l, I r) const {\n    if\
    \ (l < 0 || r < l || r > size()) {\n      throw std::out_of_range(\"flattened\
    \ range\");\n    }\n    return prefix(r) - prefix(l);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlattenedSubarraySumRows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FlattenedSubarraySumRows.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass FlattenedSubarraySumRows\
    \ {\n  using I = std::int64_t;\n  int n_;\n  std::vector<I> s_, h_, full_;\n \
    \ I start(I l) const { return l * n_ - l * (l - 1) / 2; }\n  I prefix(I k) const\
    \ {\n    int lo = 0, hi = n_ + 1;\n    while (hi - lo > 1) {\n      int m = lo\
    \ + (hi - lo) / 2;\n      if (start(m) <= k) {\n        lo = m;\n      } else\
    \ {\n        hi = m;\n      }\n    }\n    if (lo == n_) {\n      return full_.back();\n\
    \    }\n    int q = static_cast<int>(k - start(lo));\n    return full_[lo] + h_[lo\
    \ + q] - h_[lo] - static_cast<I>(q) * s_[lo];\n  }\n\npublic:\n  explicit FlattenedSubarraySumRows(const\
    \ std::vector<int> &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    I abs_bound = 0, limit = std::numeric_limits<I>::max()\
    \ / 4;\n    s_.assign(n_ + 1, 0);\n    h_ = full_ = s_;\n    for (int i = 0; i\
    \ < n_; ++i) {\n      I v = a[i], c = static_cast<I>(i + 1) * (n_ - i), mag =\
    \ v < 0 ? -v : v;\n      if (mag && c > (limit - abs_bound) / mag) {\n       \
    \ throw std::overflow_error(\"absolute contribution bound\");\n      }\n     \
    \ abs_bound += c * mag;\n      s_[i + 1] = s_[i] + v;\n      h_[i + 1] = h_[i]\
    \ + s_[i + 1];\n    }\n    I row = 0;\n    for (int i = n_ - 1; i >= 0; --i) {\n\
    \      row += static_cast<I>(n_ - i) * a[i];\n      full_[i + 1] = row;\n    }\n\
    \    for (int i = 0; i < n_; ++i) {\n      full_[i + 1] += full_[i];\n    }\n\
    \  }\n  I size() const { return start(n_); }\n  I sum(I l, I r) const {\n    if\
    \ (l < 0 || r < l || r > size()) {\n      throw std::out_of_range(\"flattened\
    \ range\");\n    }\n    return prefix(r) - prefix(l);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FlattenedSubarraySumRows.hpp
  requiredBy:
  - tests/sequence_transforms/range2_19.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FlattenedSubarraySumRows.hpp
layout: document
title: "\u5168\u533A\u9593\u548C\u3092\u958B\u59CB\u4F4D\u7F6E\u9806\u306B\u4E26\u3079\
  \u305F\u4EEE\u60F3\u5217\u306E\u7BC4\u56F2\u548C"
---

開始位置の昇順、同じ開始位置なら終了位置の昇順に、全ての非空区間和を一列に並べる。展開せず、この長い列の指定範囲の和を求める。

## API

`eez::daily::FlattenedSubarraySumRows(a); size(); sum(l,r)`

仮想列の長さと、0始まり半開区間の符号付き64ビット和。 全区間にわたる絶対寄与上界 $\sum_i\lvert a_i\rvert(i+1)(N-i)$ が INT64_MAX/4 以下の入力を扱う。超過時は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、和は $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FlattenedSubarraySumRows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FlattenedSubarraySumRows s({1,2,5,10}); assert(s.size()==10 && s.sum(1,4)==29);
}
~~~

## 成立する理由

一つの始点の行の総和は隣の行の総和に、その点が繰り返し登場する分を足せば得られる。仮想位置までに終えた全行を三角数で二分し、最後の行の途中分は元の二重累積和から引く。

**関連問題：** [CF2026D](https://codeforces.com/contest/2026/problem/D)
