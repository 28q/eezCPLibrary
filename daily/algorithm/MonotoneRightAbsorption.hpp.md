---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneRightAbsorption.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneRightAbsorption.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneRightAbsorption.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneRightAbsorption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneRightAbsorption.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct RightAbsorptionPeak\
    \ {\n  std::int64_t value;\n  int left, right;\n};\n// Merge x,y -> x+y only if\
    \ x <= y. Return a maximum survivor and the interval it absorbed.\ninline RightAbsorptionPeak\
    \ monotone_right_absorption(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  RightAbsorptionPeak\
    \ best{0, 0, 0};\n  std::int64_t s = 0;\n  int r = static_cast<int>(a.size());\n\
    \  for (int i = r - 1; i >= 0; --i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative mass\");\n    }\n    if (a[i] > s) {\n      r = i + 1;\n      s = 0;\n\
    \    }\n    s += a[i];\n    if (s > best.value || best.left == best.right) {\n\
    \      best = {s, i, r};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneRightAbsorption.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneRightAbsorption.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct RightAbsorptionPeak\
    \ {\n  std::int64_t value;\n  int left, right;\n};\n// Merge x,y -> x+y only if\
    \ x <= y. Return a maximum survivor and the interval it absorbed.\ninline RightAbsorptionPeak\
    \ monotone_right_absorption(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  RightAbsorptionPeak\
    \ best{0, 0, 0};\n  std::int64_t s = 0;\n  int r = static_cast<int>(a.size());\n\
    \  for (int i = r - 1; i >= 0; --i) {\n    if (a[i] < 0) {\n      throw std::invalid_argument(\"\
    negative mass\");\n    }\n    if (a[i] > s) {\n      r = i + 1;\n      s = 0;\n\
    \    }\n    s += a[i];\n    if (s > best.value || best.left == best.right) {\n\
    \      best = {s, i, r};\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonotoneRightAbsorption.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneRightAbsorption.hpp
layout: document
title: "\u53F3\u304C\u5DE6\u4EE5\u4E0A\u306E\u96A3\u63A5\u5BFE\u3092\u8DB3\u3057\u5408\
  \u308F\u305B\u3066\u6700\u5927\u306E\u4E00\u8981\u7D20\u3092\u4F5C\u308B"
---

非負の隣接対 $(x,y)$ で $x\le y$ なら、二つを一個の $x+y$ に置き換えられる。作れる単一要素の最大値を求める。

## API

`eez::daily::monotone_right_absorption(a)`

最大値 `value` と、それを作る半開区間 `left,right`。 返った区間を右端から左へ順に結合すればよい。空列では空区間・値0。負値は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonotoneRightAbsorption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=monotone_right_absorption({2,3,7,9,3});
    assert(x.value==21 && x.left==0 && x.right==4);
}
~~~

## 成立する理由

区間の先頭から右を一つにまとめられる最大質量を右から求める。左の値がその質量より大きければ、左を他と先に結合しても小さくならず境界は越えられない。そうでなければ全質量を結合する方が、その先さらに左を吸収できる条件でも不利にならない。

**関連問題：** [LC2789](https://leetcode.com/problems/largest-element-in-an-array-after-merge-operations/)
