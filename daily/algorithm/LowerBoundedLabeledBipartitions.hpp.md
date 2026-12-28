---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LowerBoundedLabeledBipartitions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerBoundedLabeledBipartitions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LowerBoundedLabeledBipartitions.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowerBoundedLabeledBipartitions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LowerBoundedLabeledBipartitions.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int lower_bounded_labeled_bipartitions(const std::vector<int> &a, int left,\
    \ int right) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (left\
    \ < 0 || right < 0) {\n    throw std::invalid_argument(\"negative threshold\"\
    );\n  }\n  std::int64_t total = 0;\n  for (int x : a) {\n    if (x < 0) {\n  \
    \    throw std::invalid_argument(\"negative entry\");\n    }\n    total += x;\n\
    \  }\n  if (total < std::int64_t(left) + right) {\n    return 0;\n  }\n  const\
    \ int size = std::max(left, right), M = 1000000007;\n  std::vector<int> dp(size);\n\
    \  if (size) {\n    dp[0] = 1;\n  }\n  int all = 1;\n  for (int x : a) {\n   \
    \ all = all * 2 % M;\n    for (int j = size - 1; j >= x; --j) {\n      dp[j] +=\
    \ dp[j - x];\n      if (dp[j] >= M) {\n        dp[j] -= M;\n      }\n    }\n \
    \ }\n  for (int i = 0; i < size; ++i) {\n    if (i < left) {\n      all -= dp[i];\n\
    \      if (all < 0) {\n        all += M;\n      }\n    }\n    if (i < right) {\n\
    \      all -= dp[i];\n      if (all < 0) {\n        all += M;\n      }\n    }\n\
    \  }\n  return all;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LowerBoundedLabeledBipartitions.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LowerBoundedLabeledBipartitions.hpp
layout: document
title: "\u5DE6\u53F3\u306E\u548C\u304C\u5225\u3005\u306E\u4E0B\u9650\u4EE5\u4E0A\u3068\
  \u306A\u308B\u5206\u914D\u3092\u6570\u3048\u308B"
---

非負整数列の各項を左か右へ配り、左右の和がそれぞれ $L,R$ 以上となる割当ての個数を求める。

## API

`eez::daily::lower_bounded_labeled_bipartitions(a,left,right)`

位置を区別し、結果を 1000000007 で割った余りを返す。 入力と両下限は非負。下限0の側は空でもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $B=\max(L,R)$ として $O(N\max(1,B))$ 時間、$O(B)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LowerBoundedLabeledBipartitions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(lower_bounded_labeled_bipartitions({1,2,3,4},4,4)==6);
}
~~~

## 成立する理由

全体の和が下限和未満なら不可能。それ以外では左不足と右不足が同時に成立しない。低い和だけの部分集合 DP でそれぞれを全割当て数から引く。

**関連問題：** [LC2518](https://leetcode.com/problems/number-of-great-partitions/)
