---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_61.cpp
    title: tests/sequence_transforms/range2_61.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSubsetTargetProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSubsetTargetProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CappedSubsetTargetProfile.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSubsetTargetProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSubsetTargetProfile.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\nnamespace eez::daily {\n\
    inline std::vector<bool> capped_subset_target_profile(const std::vector<int> &a,\
    \ int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative K\");\n  }\n  int n = int(a.size());\n\
    \  std::vector<int> f(n + 1);\n  for (int v : a) {\n    if (v < 0) {\n      throw\
    \ std::invalid_argument(\"negative entry\");\n    }\n    ++f[std::min(n, v)];\n\
    \  }\n  std::vector<bool> dp(std::size_t(k) + 1), out(n);\n  dp[0] = true;\n \
    \ int rem = n - f[0];\n  for (int x = 1; x <= n; ++x) {\n    for (int t = 0; t\
    \ <= std::min(k / x, rem); ++t) {\n      if (dp[k - t * x]) {\n        out[x -\
    \ 1] = true;\n        break;\n      }\n    }\n    for (int q = 0; q < f[x]; ++q)\
    \ {\n      for (int j = k; j >= x; --j) {\n        dp[j] = dp[j] || dp[j - x];\n\
    \      }\n    }\n    rem -= f[x];\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedSubsetTargetProfile.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedSubsetTargetProfile.hpp
layout: document
title: "\u5024\u3092\u5207\u308A\u8A70\u3081\u308B\u5168\u4E0A\u9650\u306B\u3064\u3044\
  \u3066\u76EE\u6A19\u90E8\u5206\u96C6\u5408\u548C\u3092\u5224\u5B9A\u3059\u308B"
---

非負整数列の各要素を $\min(A_i,x)$ に置き換える。各 $x=1,\ldots,N$ について部分集合和を $K$ にできるか判定する。

## API

`eez::daily::capped_subset_target_profile(a,k)`

戻り列[x−1]が上限 x の真偽。K は非負、空集合も許す。

**計算量：** $O(N(K+1))$ 時間、$O(N+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CappedSubsetTargetProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((capped_subset_target_profile({4,3,2,4},5)==std::vector<bool>{false,false,true,true}));
}
~~~

## 成立する理由

上限未満の項を通常の部分集合 DP に一度ずつ加える。残った各項は全て x なので、その採用数を試せばよい。

**関連問題：** [LC3685](https://leetcode.com/problems/subsequence-sum-after-capping-elements/)
