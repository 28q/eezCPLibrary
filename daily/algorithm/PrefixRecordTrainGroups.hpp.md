---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_11.cpp
    title: tests/sequence_transforms/range2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRecordTrainGroups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRecordTrainGroups.hpp
  bundledCode: "#line 2 \"daily/algorithm/PrefixRecordTrainGroups.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRecordTrainGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRecordTrainGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass PrefixRecordTrainGroups {\n  std::vector<int> a_;\n  std::set<int>\
    \ leaders_;\n  void valid(int i) const {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= a_.size()) {\n      throw std::out_of_range(\"invalid position\");\n    }\n\
    \  }\n\npublic:\n  explicit PrefixRecordTrainGroups(const std::vector<int> &a)\
    \ : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < (int)a.size(); ++i) {\n      if (leaders_.empty() || a[i] <\
    \ a[*leaders_.rbegin()]) {\n        leaders_.emplace_hint(leaders_.end(), i);\n\
    \      }\n    }\n  }\n  void decrease_to(int i, int cap) {\n    valid(i);\n  \
    \  if (cap > a_[i]) {\n      throw std::invalid_argument(\"not a decrease\");\n\
    \    }\n    a_[i] = cap;\n    auto it = leaders_.lower_bound(i);\n    if (it !=\
    \ leaders_.begin() && a_[*std::prev(it)] <= cap) {\n      return;\n    }\n   \
    \ it = leaders_.insert(it, i);\n    for (++it; it != leaders_.end() && a_[*it]\
    \ >= cap;) {\n      it = leaders_.erase(it);\n    }\n  }\n  int group_count()\
    \ const { return static_cast<int>(leaders_.size()); }\n  int speed(int i) const\
    \ {\n    valid(i);\n    return a_[*std::prev(leaders_.upper_bound(i))];\n  }\n\
    \  std::vector<int> leaders() const { return {leaders_.begin(), leaders_.end()};\
    \ }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixRecordTrainGroups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixRecordTrainGroups.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <iterator>\n#include <limits>\n\
    #include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass PrefixRecordTrainGroups {\n  std::vector<int> a_;\n  std::set<int>\
    \ leaders_;\n  void valid(int i) const {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= a_.size()) {\n      throw std::out_of_range(\"invalid position\");\n    }\n\
    \  }\n\npublic:\n  explicit PrefixRecordTrainGroups(const std::vector<int> &a)\
    \ : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < (int)a.size(); ++i) {\n      if (leaders_.empty() || a[i] <\
    \ a[*leaders_.rbegin()]) {\n        leaders_.emplace_hint(leaders_.end(), i);\n\
    \      }\n    }\n  }\n  void decrease_to(int i, int cap) {\n    valid(i);\n  \
    \  if (cap > a_[i]) {\n      throw std::invalid_argument(\"not a decrease\");\n\
    \    }\n    a_[i] = cap;\n    auto it = leaders_.lower_bound(i);\n    if (it !=\
    \ leaders_.begin() && a_[*std::prev(it)] <= cap) {\n      return;\n    }\n   \
    \ it = leaders_.insert(it, i);\n    for (++it; it != leaders_.end() && a_[*it]\
    \ >= cap;) {\n      it = leaders_.erase(it);\n    }\n  }\n  int group_count()\
    \ const { return static_cast<int>(leaders_.size()); }\n  int speed(int i) const\
    \ {\n    valid(i);\n    return a_[*std::prev(leaders_.upper_bound(i))];\n  }\n\
    \  std::vector<int> leaders() const { return {leaders_.begin(), leaders_.end()};\
    \ }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixRecordTrainGroups.hpp
  requiredBy:
  - tests/sequence_transforms/range2_11.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixRecordTrainGroups.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u6700\u5C0F\u5024\u5217\u306E\u6975\u5927\u540C\u5024\u533A\
  \u9593\u3092\u70B9\u6E1B\u7B97\u3067\u66F4\u65B0"
---

整数列の各位置の実値を、その接頭辞の最小値とする。一点の元の値を順次減らしたとき、実値が等しい極大連続区間を求める。

## API

`eez::daily::PrefixRecordTrainGroups(a); decrease_to(i,cap); group_count(); speed(i); leaders()`

グループ数・各位置の実速度・先頭位置列。 `decrease_to` は元の上限より大きい値を拒否。符号付き速度は相対的な大小として扱う。不正添字は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新列 $Q$ 回で $O((N+Q)\log N)$、速度参照 $O(\log N)$、先頭列の出力 $O(G)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixRecordTrainGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    PrefixRecordTrainGroups p({5,3,4,2}); assert(p.group_count()==3); p.decrease_to(0,3); assert(p.group_count()==2 && p.speed(2)==3);
}
~~~

## 成立する理由

実速度は先頭からの累積最小値に一致する。点を下げて新しい最小値になると、その右にある同値以上の記録だけが吸収される。一度除いた記録は次の点更新でしか再追加されない。

**関連問題：** [CF1690G](https://codeforces.com/problemset/problem/1690/G)
