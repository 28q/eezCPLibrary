---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeClearPrefix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRangeClearPrefix.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IndependentRangeClearPrefix.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRangeClearPrefix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeClearPrefix.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<int>\nindependent_range_clear_prefix(const\
    \ std::vector<int> &a,\n                               const std::vector<std::array<int,\
    \ 3>> &ops) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (ops.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many operations\");\n  }\n  int n = int(a.size());\n\
    \  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative\
    \ requirement\");\n    }\n  }\n  for (auto [l, r, v] : ops) {\n    if (l < 0 ||\
    \ l > r || r > n || v < 0) {\n      throw std::invalid_argument(\"invalid range\
    \ capacity\");\n    }\n  }\n  std::vector<std::int64_t> diff(n + 1);\n  std::int64_t\
    \ cap = 0;\n  int t = 0;\n  for (int i = 0; i < n; ++i) {\n    cap += diff[i];\n\
    \    while (cap < a[i]) {\n      if (t == (int)ops.size()) {\n        return std::nullopt;\n\
    \      }\n      auto [l, r, v] = ops[t++];\n      if (r <= i || r == l) {\n  \
    \      continue;\n      }\n      if (l <= i) {\n        cap += v;\n      } else\
    \ {\n        diff[l] += v;\n      }\n      diff[r] -= v;\n    }\n  }\n  return\
    \ t;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentRangeClearPrefix.hpp
  requiredBy:
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentRangeClearPrefix.hpp
layout: document
title: "\u533A\u9593\u5185\u306E\u5404\u70B9\u3092\u72EC\u7ACB\u306B\u6E1B\u3089\u3057\
  \u3066\u5168\u8981\u7D20\u3092 0 \u306B\u3067\u304D\u308B\u6700\u77ED\u6307\u793A\
  \u5217"
---

非負整数列と区間指示列が与えられる。一つの指示は、区間内の各点を独立に 0 以上指定上限以下だけ減らせる。全要素を 0 にできる最短の指示接頭辞を求める。

## API

`eez::daily::independent_range_clear_prefix(a,operations)`

必要な指示件数。既に 0 なら 0、全件でも不足なら nullopt。 0 始まりの {l,r,cap} で対象は半開区間。攻撃回数などの共有予算ではなく、各点ごとの上限である。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+Q)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndependentRangeClearPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(independent_range_clear_prefix({2,0,2},{ {0,3,1},{0,3,1},{1,2,9} })==2);
}
~~~

## 成立する理由

各位置で利用可能な容量総和がその位置の必要量以上であることが必要十分。左から走査し、不足する地点でだけ未使用の次の指示を消費する。以後の容量差分を更新すれば、二分探索なしで最短接頭辞を得られる。

**関連問題：** [LC3356](https://leetcode.com/problems/zero-array-transformation-ii/)
