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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRunStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRunStatistics.hpp
  bundledCode: "#line 2 \"daily/algorithm/EditableRunStatistics.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRunStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRunStatistics.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nclass EditableRunStatistics {\n  std::vector<int> a_;\n\
    \  std::set<int> cuts_;\n  std::multiset<int> lengths_;\n  std::int64_t total_\
    \ = 0;\n  void change(int p, bool boundary) {\n    int n = static_cast<int>(a_.size());\n\
    \    if (p <= 0 || p >= n) {\n      return;\n    }\n    auto it = cuts_.lower_bound(p);\n\
    \    if ((*it == p) == boundary) {\n      return;\n    }\n    auto weight = std::int64_t(p)\
    \ * (n - p);\n    if (boundary) {\n      int r = *it, l = *std::prev(it);\n  \
    \    lengths_.erase(lengths_.find(r - l));\n      lengths_.insert(p - l);\n  \
    \    lengths_.insert(r - p);\n      cuts_.insert(it, p);\n      total_ += weight;\n\
    \    } else {\n      int l = *std::prev(it), r = *std::next(it);\n      lengths_.erase(lengths_.find(p\
    \ - l));\n      lengths_.erase(lengths_.find(r - p));\n      lengths_.insert(r\
    \ - l);\n      cuts_.erase(it);\n      total_ -= weight;\n    }\n  }\n\npublic:\n\
    \  explicit EditableRunStatistics(const std::vector<int> &a) : a_(a) {\n    if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \      throw std::length_error(\"sequence too long\");\n    }\n    if (a.size()\
    \ > 3000000) {\n      throw std::length_error(\"run-count sum domain exceeded\"\
    );\n    }\n    int n = static_cast<int>(a.size());\n    cuts_ = {0, n};\n    total_\
    \ = std::int64_t(n) * (n + 1) / 2;\n    if (n) {\n      lengths_.insert(n);\n\
    \    }\n    for (int i = 1; i < n; ++i) {\n      if (a[i - 1] != a[i]) {\n   \
    \     change(i, true);\n      }\n    }\n  }\n  void set(int i, int x) {\n    if\
    \ (i < 0 || static_cast<std::size_t>(i) >= a_.size()) {\n      throw std::out_of_range(\"\
    invalid position\");\n    }\n    a_[i] = x;\n    if (i) {\n      change(i, a_[i\
    \ - 1] != x);\n    }\n    if (i + 1 < static_cast<int>(a_.size())) {\n      change(i\
    \ + 1, x != a_[i + 1]);\n    }\n  }\n  int longest() const { return lengths_.empty()\
    \ ? 0 : *lengths_.rbegin(); }\n  std::int64_t all_subarray_runs() const { return\
    \ total_; }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRunStatistics.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRunStatistics.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nclass EditableRunStatistics {\n  std::vector<int> a_;\n\
    \  std::set<int> cuts_;\n  std::multiset<int> lengths_;\n  std::int64_t total_\
    \ = 0;\n  void change(int p, bool boundary) {\n    int n = static_cast<int>(a_.size());\n\
    \    if (p <= 0 || p >= n) {\n      return;\n    }\n    auto it = cuts_.lower_bound(p);\n\
    \    if ((*it == p) == boundary) {\n      return;\n    }\n    auto weight = std::int64_t(p)\
    \ * (n - p);\n    if (boundary) {\n      int r = *it, l = *std::prev(it);\n  \
    \    lengths_.erase(lengths_.find(r - l));\n      lengths_.insert(p - l);\n  \
    \    lengths_.insert(r - p);\n      cuts_.insert(it, p);\n      total_ += weight;\n\
    \    } else {\n      int l = *std::prev(it), r = *std::next(it);\n      lengths_.erase(lengths_.find(p\
    \ - l));\n      lengths_.erase(lengths_.find(r - p));\n      lengths_.insert(r\
    \ - l);\n      cuts_.erase(it);\n      total_ -= weight;\n    }\n  }\n\npublic:\n\
    \  explicit EditableRunStatistics(const std::vector<int> &a) : a_(a) {\n    if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \      throw std::length_error(\"sequence too long\");\n    }\n    if (a.size()\
    \ > 3000000) {\n      throw std::length_error(\"run-count sum domain exceeded\"\
    );\n    }\n    int n = static_cast<int>(a.size());\n    cuts_ = {0, n};\n    total_\
    \ = std::int64_t(n) * (n + 1) / 2;\n    if (n) {\n      lengths_.insert(n);\n\
    \    }\n    for (int i = 1; i < n; ++i) {\n      if (a[i - 1] != a[i]) {\n   \
    \     change(i, true);\n      }\n    }\n  }\n  void set(int i, int x) {\n    if\
    \ (i < 0 || static_cast<std::size_t>(i) >= a_.size()) {\n      throw std::out_of_range(\"\
    invalid position\");\n    }\n    a_[i] = x;\n    if (i) {\n      change(i, a_[i\
    \ - 1] != x);\n    }\n    if (i + 1 < static_cast<int>(a_.size())) {\n      change(i\
    \ + 1, x != a_[i + 1]);\n    }\n  }\n  int longest() const { return lengths_.empty()\
    \ ? 0 : *lengths_.rbegin(); }\n  std::int64_t all_subarray_runs() const { return\
    \ total_; }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EditableRunStatistics.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EditableRunStatistics.hpp
layout: document
title: "\u4E00\u70B9\u66F4\u65B0\u5F8C\u306E\u6700\u9577\u540C\u5024\u9023\u7D9A\u533A\
  \u9593\u3068\u5168\u533A\u9593\u306E\u540C\u5024\u533A\u9593\u6570\u7DCF\u548C"
---

整数列の一点を随時置き換える。現在の最長同値連の長さと、全ての非空区間について区間内の同値連数を足し合わせた値を答える。

## API

`eez::daily::EditableRunStatistics(a); set(i,x); longest(); all_subarray_runs()`

最長長 `longest()`、全区間の連数総和 `all_subarray_runs()`。 色や値は任意の int。64-bit 総和を保証するため $N\le3\cdot10^6$。不正な位置は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間 $O(N\log N)$、領域 $O(N)$、更新 $O(\log N)$、照会 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/EditableRunStatistics.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    EditableRunStatistics p({1,1,2}); assert(p.longest()==2 && p.all_subarray_runs()==8); p.set(2,1); assert(p.longest()==3 && p.all_subarray_runs()==6);
}
~~~

## 成立する理由

全ての非空区間はまず一連分を持つ。境目 $p$（位置 $p-1,p$ の値が異なる）は、それを跨ぐ区間 $p(N-p)$ 個でさらに一連を作る。一点更新では二箇所だけこの条件が変わり得る。境界集合と連長の多重集合を同時に分割・統合して最長も維持する。

**関連問題：** [CSES 1188](https://codeforces.com/problemset/problem/1715/C)
