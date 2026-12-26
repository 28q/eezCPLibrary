---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDigitSumRewrites.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDigitSumRewrites.hpp
  bundledCode: "#line 2 \"daily/algorithm/RangeDigitSumRewrites.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDigitSumRewrites.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDigitSumRewrites.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <set>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RangeDigitSumRewrites {\n \
    \ std::vector<int> a_;\n  std::set<int> active_;\n\npublic:\n  explicit RangeDigitSumRewrites(const\
    \ std::vector<int> &a) : a_(a) {\n    static_assert(std::numeric_limits<int>::digits\
    \ == 31, \"32-bit int required\");\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < static_cast<int>(a.size()); ++i) {\n      if (a[i] < 0) {\n\
    \        throw std::invalid_argument(\"negative value\");\n      }\n      if (a[i]\
    \ >= 10) {\n        active_.insert(i);\n      }\n    }\n  }\n  int at(int i) const\
    \ { return a_.at(static_cast<std::size_t>(i)); }\n  int apply(int l, int r) {\n\
    \    if (l < 0 || l > r || r > static_cast<int>(a_.size())) {\n      throw std::out_of_range(\"\
    bad interval\");\n    }\n    int count = 0;\n    for (auto it = active_.lower_bound(l);\
    \ it != active_.end() && *it < r;) {\n      int i = *it, x = a_[i], sum = 0;\n\
    \      while (x) {\n        sum += x % 10;\n        x /= 10;\n      }\n      a_[i]\
    \ = sum;\n      ++count;\n      if (sum < 10) {\n        it = active_.erase(it);\n\
    \      } else {\n        ++it;\n      }\n    }\n    return count;\n  }\n};\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDigitSumRewrites.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDigitSumRewrites.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <set>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nclass RangeDigitSumRewrites {\n \
    \ std::vector<int> a_;\n  std::set<int> active_;\n\npublic:\n  explicit RangeDigitSumRewrites(const\
    \ std::vector<int> &a) : a_(a) {\n    static_assert(std::numeric_limits<int>::digits\
    \ == 31, \"32-bit int required\");\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < static_cast<int>(a.size()); ++i) {\n      if (a[i] < 0) {\n\
    \        throw std::invalid_argument(\"negative value\");\n      }\n      if (a[i]\
    \ >= 10) {\n        active_.insert(i);\n      }\n    }\n  }\n  int at(int i) const\
    \ { return a_.at(static_cast<std::size_t>(i)); }\n  int apply(int l, int r) {\n\
    \    if (l < 0 || l > r || r > static_cast<int>(a_.size())) {\n      throw std::out_of_range(\"\
    bad interval\");\n    }\n    int count = 0;\n    for (auto it = active_.lower_bound(l);\
    \ it != active_.end() && *it < r;) {\n      int i = *it, x = a_[i], sum = 0;\n\
    \      while (x) {\n        sum += x % 10;\n        x /= 10;\n      }\n      a_[i]\
    \ = sum;\n      ++count;\n      if (sum < 10) {\n        it = active_.erase(it);\n\
    \      } else {\n        ++it;\n      }\n    }\n    return count;\n  }\n};\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RangeDigitSumRewrites.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeDigitSumRewrites.hpp
layout: document
title: "\u533A\u9593\u306E\u5404\u6574\u6570\u3092\u6841\u548C\u3067\u7F6E\u63DB\u3057\
  \u3001\u4EFB\u610F\u306E\u4F4D\u7F6E\u3092\u8AAD\u3080"
---

非負整数列の指定半開区間を各値の十進桁和で一回置換する。この更新と一点参照をオンラインで処理する。

## API

`eez::daily::RangeDigitSumRewrites(a); apply(l,r); at(i)`

元列を保持するオブジェクト。区間更新で実際に変化した点数も返す。 0 始まり。値が負なら `invalid_argument`、範囲外・逆向きの添字は `out_of_range`。値は 32-bit 非負 int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、一点参照 $O(1)$。$Q$ 回の区間更新の合計は $O((N+Q)\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeDigitSumRewrites.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeDigitSumRewrites s({99,7,128}); assert(s.apply(0,3)==2 && s.at(2)==11); assert(s.apply(0,1)==1 && s.at(0)==9);
}
~~~

## 成立する理由

一桁なら次回以降も変化しないので候補集合には二桁以上の位置だけを持つ。32-bit 非負整数の桁和は 90 以下で、その後は高々 18、さらに一桁となるため、各位置の実更新は合計 3 回以下。位置の昇順走査で取りこぼしも重複もない。

**関連問題：** [CF1791F](https://codeforces.com/problemset/problem/1791/F)
