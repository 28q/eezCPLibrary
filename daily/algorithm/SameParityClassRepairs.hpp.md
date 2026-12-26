---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SameParityClassRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameParityClassRepairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/SameParityClassRepairs.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameParityClassRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameParityClassRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ParityClassPlan\
    \ {\n  int changes, even, odd;\n};\ninline ParityClassPlan same_parity_class_repairs(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  std::array<std::map<int, int>, 2> cnt;\n  for (int\
    \ i = 0; i < static_cast<int>(a.size()); ++i) {\n    ++cnt[i % 2][a[i]];\n  }\n\
    \  std::array<std::vector<E>, 2> top;\n  for (int s = 0; s < 2; ++s) {\n    auto\
    \ &v = top[s];\n    for (auto [x, k] : cnt[s]) {\n      v.emplace_back(k, x);\n\
    \    }\n    int fresh = 0;\n    while (v.size() < 2) {\n      while (cnt[s].contains(fresh))\
    \ {\n        ++fresh;\n      }\n      v.emplace_back(0, fresh++);\n    }\n   \
    \ std::sort(v.begin(), v.end(), std::greater<E>());\n    v.resize(2);\n  }\n \
    \ int n = static_cast<int>(a.size());\n  ParityClassPlan best{n + 1, 0, 1};\n\
    \  for (auto [u, x] : top[0]) {\n    for (auto [v, y] : top[1]) {\n      if (x\
    \ != y && n - u - v < best.changes) {\n        best = {n - u - v, x, y};\n   \
    \   }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameParityClassRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SameParityClassRepairs.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct ParityClassPlan\
    \ {\n  int changes, even, odd;\n};\ninline ParityClassPlan same_parity_class_repairs(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  std::array<std::map<int, int>, 2> cnt;\n  for (int\
    \ i = 0; i < static_cast<int>(a.size()); ++i) {\n    ++cnt[i % 2][a[i]];\n  }\n\
    \  std::array<std::vector<E>, 2> top;\n  for (int s = 0; s < 2; ++s) {\n    auto\
    \ &v = top[s];\n    for (auto [x, k] : cnt[s]) {\n      v.emplace_back(k, x);\n\
    \    }\n    int fresh = 0;\n    while (v.size() < 2) {\n      while (cnt[s].contains(fresh))\
    \ {\n        ++fresh;\n      }\n      v.emplace_back(0, fresh++);\n    }\n   \
    \ std::sort(v.begin(), v.end(), std::greater<E>());\n    v.resize(2);\n  }\n \
    \ int n = static_cast<int>(a.size());\n  ParityClassPlan best{n + 1, 0, 1};\n\
    \  for (auto [u, x] : top[0]) {\n    for (auto [v, y] : top[1]) {\n      if (x\
    \ != y && n - u - v < best.changes) {\n        best = {n - u - v, x, y};\n   \
    \   }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SameParityClassRepairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SameParityClassRepairs.hpp
layout: document
title: "\u5076\u5947\u4F4D\u7F6E\u3092\u5225\u3005\u306E\u5B9A\u6570\u3078\u6700\u5C11\
  \u7F6E\u63DB\u3059\u308B"
---

任意の点を任意の整数へ置換できる。偶数位置はすべて一つの値、奇数位置はすべてそれとは異なる一つの値に揃える最少回数を求める。

## API

`eez::daily::same_parity_class_repairs(a)`

最少の置換回数と偶数・奇数位置の目標値。 長さ 0 または 1 でも、使われない側には別の整数を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SameParityClassRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=same_parity_class_repairs({3,1,3,2,4,3}); assert(p.changes==3);
}
~~~

## 成立する理由

置換数は各位置クラスで既に目標に一致する個数を引いたもの。片方の値を固定して除外しても、もう片方の最良候補はその最頻値と次点のいずれかにある。未出現値の頻度 0 の候補も用意する。

**関連問題：** [LC2170](https://leetcode.com/problems/minimum-operations-to-make-the-array-alternating/)
