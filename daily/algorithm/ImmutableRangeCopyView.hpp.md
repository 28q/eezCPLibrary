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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ImmutableRangeCopyView.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImmutableRangeCopyView.hpp
  bundledCode: "#line 2 \"daily/algorithm/ImmutableRangeCopyView.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImmutableRangeCopyView.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImmutableRangeCopyView.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RangeCopyValue {\n  int value;\n  std::optional<int>\
    \ source;\n};\nclass ImmutableRangeCopyView {\n  std::vector<int> from_, initial_;\n\
    \  std::size_t size_ = 1;\n  std::vector<std::pair<std::uint64_t, int>> stamp_;\n\
    \  std::uint64_t time_ = 0;\n\npublic:\n  ImmutableRangeCopyView(const std::vector<int>\
    \ &a, const std::vector<int> &b)\n      : from_(a), initial_(b) {\n    if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n      throw\
    \ std::length_error(\"sequence too long\");\n    }\n    if (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"target too long\");\n    }\n    while\
    \ (size_ < b.size()) {\n      size_ *= 2;\n    }\n    stamp_.resize(2 * size_);\n\
    \  }\n  void copy(int src, int dst, int len) {\n    if (src < 0 || dst < 0 ||\
    \ len < 0 ||\n        std::int64_t(src) + len > static_cast<std::int64_t>(from_.size())\
    \ ||\n        std::int64_t(dst) + len > static_cast<std::int64_t>(initial_.size()))\
    \ {\n      throw std::out_of_range(\"invalid copy\");\n    }\n    if (!len) {\n\
    \      return;\n    }\n    if (time_ == std::numeric_limits<std::uint64_t>::max())\
    \ {\n      throw std::overflow_error(\"exhausted timestamps\");\n    }\n    auto\
    \ mark = std::pair(++time_, src - dst);\n    for (std::size_t l = size_ + dst,\
    \ r = l + len; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        stamp_[l++]\
    \ = mark;\n      }\n      if (r & 1) {\n        stamp_[--r] = mark;\n      }\n\
    \    }\n  }\n  RangeCopyValue at(int i) const {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= initial_.size()) {\n      throw std::out_of_range(\"invalid point\");\n \
    \   }\n    std::pair<std::uint64_t, int> best{};\n    for (auto p = size_ + i;\
    \ p; p /= 2) {\n      best = std::max(best, stamp_[p]);\n    }\n    if (!best.first)\
    \ {\n      return {initial_[i], std::nullopt};\n    }\n    int j = i + best.second;\n\
    \    return {from_[j], j};\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ImmutableRangeCopyView.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ImmutableRangeCopyView.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct RangeCopyValue {\n  int value;\n  std::optional<int>\
    \ source;\n};\nclass ImmutableRangeCopyView {\n  std::vector<int> from_, initial_;\n\
    \  std::size_t size_ = 1;\n  std::vector<std::pair<std::uint64_t, int>> stamp_;\n\
    \  std::uint64_t time_ = 0;\n\npublic:\n  ImmutableRangeCopyView(const std::vector<int>\
    \ &a, const std::vector<int> &b)\n      : from_(a), initial_(b) {\n    if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n      throw\
    \ std::length_error(\"sequence too long\");\n    }\n    if (b.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"target too long\");\n    }\n    while\
    \ (size_ < b.size()) {\n      size_ *= 2;\n    }\n    stamp_.resize(2 * size_);\n\
    \  }\n  void copy(int src, int dst, int len) {\n    if (src < 0 || dst < 0 ||\
    \ len < 0 ||\n        std::int64_t(src) + len > static_cast<std::int64_t>(from_.size())\
    \ ||\n        std::int64_t(dst) + len > static_cast<std::int64_t>(initial_.size()))\
    \ {\n      throw std::out_of_range(\"invalid copy\");\n    }\n    if (!len) {\n\
    \      return;\n    }\n    if (time_ == std::numeric_limits<std::uint64_t>::max())\
    \ {\n      throw std::overflow_error(\"exhausted timestamps\");\n    }\n    auto\
    \ mark = std::pair(++time_, src - dst);\n    for (std::size_t l = size_ + dst,\
    \ r = l + len; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        stamp_[l++]\
    \ = mark;\n      }\n      if (r & 1) {\n        stamp_[--r] = mark;\n      }\n\
    \    }\n  }\n  RangeCopyValue at(int i) const {\n    if (i < 0 || static_cast<std::size_t>(i)\
    \ >= initial_.size()) {\n      throw std::out_of_range(\"invalid point\");\n \
    \   }\n    std::pair<std::uint64_t, int> best{};\n    for (auto p = size_ + i;\
    \ p; p /= 2) {\n      best = std::max(best, stamp_[p]);\n    }\n    if (!best.first)\
    \ {\n      return {initial_[i], std::nullopt};\n    }\n    int j = i + best.second;\n\
    \    return {from_[j], j};\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ImmutableRangeCopyView.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ImmutableRangeCopyView.hpp
layout: document
title: "\u56FA\u5B9A\u5143\u5217\u306E\u4EFB\u610F\u533A\u9593\u3092\u4E0A\u66F8\u304D\
  \u8907\u5199\u3057\u3066\u73FE\u5728\u70B9\u3092\u7167\u4F1A\u3059\u308B"
---

固定元列 $A$ の任意の区間を、同じ長さだけ別列 $B$ の指定位置へコピーできる。上書きの重なる操作後に $B_i$ の値と由来を求める。

## API

`eez::daily::ImmutableRangeCopyView(source, initial); copy(src, dst, length); at(i)`

現在値と元列での添字。初期 $B_i$ のままなら由来は `nullopt`。 0 始まり。二列の長さは異なってもよい（各々 INT_MAX/2 以下）。範囲違反は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(|A|+|B|)$、区間複写・一点照会は $O(\log(|B|+2))$。

## 使用例

~~~cpp
#include "daily/algorithm/ImmutableRangeCopyView.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ImmutableRangeCopyView p({8,4,9},{1,2,3}); p.copy(1,0,2); assert(p.at(1).value==9 && p.at(1).source==2 && !p.at(2).source);
}
~~~

## 成立する理由

コピーを区間木の標準区間に分け、各節点に（更新時刻、元と先の添字差）を記録する。ある位置の葉から根までで最も新しい更新が最後に書いたコピーに一致し、元列は変わらないので差だけで元の値を取り出せる。

**関連問題：** [CF292E](https://codeforces.com/problemset/problem/292/E)
