---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneReplacementNondecreasingRun.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneReplacementNondecreasingRun.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneReplacementNondecreasingRun.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneReplacementNondecreasingRun.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneReplacementNondecreasingRun.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\nnamespace eez::daily {\n\
    struct OneReplacedRun {\n  int left = 0, end = 0, index = -1, value = 0;\n};\n\
    inline OneReplacedRun one_replacement_nondecreasing_run(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<int> L(n), R(n);\n  for (int i = 0; i < n; ++i)\
    \ {\n    L[i] = i && a[i - 1] <= a[i] ? L[i - 1] : i;\n  }\n  for (int i = n -\
    \ 1; i >= 0; --i) {\n    R[i] = i + 1 < n && a[i] <= a[i + 1] ? R[i + 1] : i +\
    \ 1;\n  }\n  OneReplacedRun b;\n  auto test = [&](int l, int r, int i, int v)\
    \ {\n    if (r - l > b.end - b.left) {\n      b = {l, r, i, v};\n    }\n  };\n\
    \  for (int i = 0; i < n; ++i) {\n    test(L[i], R[i], -1, 0);\n    if (i) {\n\
    \      test(L[i - 1], i + 1, i, a[i - 1]);\n    }\n    if (i + 1 < n) {\n    \
    \  test(i, R[i + 1], i, a[i + 1]);\n    }\n    if (i && i + 1 < n && a[i - 1]\
    \ <= a[i + 1]) {\n      test(L[i - 1], R[i + 1], i, a[i - 1]);\n    }\n  }\n \
    \ return b;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneReplacementNondecreasingRun.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneReplacementNondecreasingRun.hpp
layout: document
title: "\u4E00\u9805\u3092\u5909\u66F4\u3057\u3066\u5F97\u3089\u308C\u308B\u6700\u9577\
  \u975E\u6E1B\u5C11\u533A\u9593\u3092\u5FA9\u5143\u3059\u308B"
---

整数列の高々一項を任意の整数に取り替え、非減少となる最長の連続区間を求める。

## API

`eez::daily::one_replacement_nondecreasing_run(a)`

半開区間 left,end と変更する index,value。変更不要は index=−1。空列は空区間。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneReplacementNondecreasingRun.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_replacement_nondecreasing_run({1,2,3,1,2}); assert(p.end-p.left==4);
}
~~~

## 成立する理由

各位置で終わる・始まる非減少ランを求める。変更点の片側だけへ伸ばす場合と、両隣が大小条件を満たしてランを連結できる場合を比べる。

**関連問題：** [LC3738](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)
