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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DecliningTrackRewardIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecliningTrackRewardIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/DecliningTrackRewardIndex.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecliningTrackRewardIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecliningTrackRewardIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass DecliningTrackRewardIndex {\n  using I = std::int64_t;\n  std::vector<I>\
    \ p_;\n\npublic:\n  explicit DecliningTrackRewardIndex(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    p_.push_back(0);\n\
    \    for (int x : a) {\n      if (x <= 0) {\n        throw std::invalid_argument(\"\
    nonpositive track\");\n      }\n      p_.push_back(p_.back() + x);\n    }\n  }\n\
    \  std::pair<int, I> finish(int start, int u) const {\n    int n = static_cast<int>(p_.size())\
    \ - 1;\n    if (start < 0 || start >= n) {\n      throw std::out_of_range(\"starting\
    \ track\");\n    }\n    auto begin = p_.begin() + start + 1;\n    auto it = std::lower_bound(begin,\
    \ p_.end(), p_[start] + static_cast<I>(u) + 1);\n    auto score = [&](I end) {\n\
    \      I d = 2 * (end - p_[start]) - (2 * static_cast<I>(u) + 1);\n      return\
    \ d < 0 ? -d : d;\n    };\n    if (it == p_.end() || (it != begin && score(*(it\
    \ - 1)) <= score(*it))) {\n      --it;\n    }\n    return {static_cast<int>(it\
    \ - p_.begin()) - 1, *it - p_[start]};\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecliningTrackRewardIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DecliningTrackRewardIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass DecliningTrackRewardIndex {\n  using I = std::int64_t;\n  std::vector<I>\
    \ p_;\n\npublic:\n  explicit DecliningTrackRewardIndex(const std::vector<int>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    p_.push_back(0);\n\
    \    for (int x : a) {\n      if (x <= 0) {\n        throw std::invalid_argument(\"\
    nonpositive track\");\n      }\n      p_.push_back(p_.back() + x);\n    }\n  }\n\
    \  std::pair<int, I> finish(int start, int u) const {\n    int n = static_cast<int>(p_.size())\
    \ - 1;\n    if (start < 0 || start >= n) {\n      throw std::out_of_range(\"starting\
    \ track\");\n    }\n    auto begin = p_.begin() + start + 1;\n    auto it = std::lower_bound(begin,\
    \ p_.end(), p_[start] + static_cast<I>(u) + 1);\n    auto score = [&](I end) {\n\
    \      I d = 2 * (end - p_[start]) - (2 * static_cast<I>(u) + 1);\n      return\
    \ d < 0 ? -d : d;\n    };\n    if (it == p_.end() || (it != begin && score(*(it\
    \ - 1)) <= score(*it))) {\n      --it;\n    }\n    return {static_cast<int>(it\
    \ - p_.begin()) - 1, *it - p_[start]};\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DecliningTrackRewardIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_19.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DecliningTrackRewardIndex.hpp
layout: document
title: "\u63A5\u982D\u7D2F\u7A4D\u9577\u306B\u5BFE\u3059\u308B\u7B49\u5DEE\u6570\u5217\
  \u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B\u533A\u9593\u53F3\u7AEF"
---

正整数列 A と開始添字 l、整数 U が与えられる。l≤r を満たす右端 r を選び、区間 [l,r] の総和 S に対する等差数列 U+(U−1)+…+(U−S+1) を最大化する右端を求める。

## API

`eez::daily::DecliningTrackRewardIndex(a); finish(start,u)`

最適な0始まりの最終トラックと通過区画数。同点なら最左。 トラック長は正、最初の報酬は任意の int。非常に長い場合でも二次得点を直接乗算しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、問い合わせ $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DecliningTrackRewardIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DecliningTrackRewardIndex p({2,3,2}); auto q=p.finish(0,4); assert(q.first==1 && q.second==5);
}
~~~

## 成立する理由

通過数 $t$ の得点は $t(2U+1-t)/2$ なので、$2t$ が $2U+1$ に最も近い終了候補が最適。累積区画数は厳密増加であり、境界の前後二つだけを比較すればよい。

**関連問題：** [CF1933E](https://codeforces.com/contest/1933/problem/E)
