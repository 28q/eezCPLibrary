---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRepairArithmeticRun.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRepairArithmeticRun.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleRepairArithmeticRun.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRepairArithmeticRun.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRepairArithmeticRun.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\nnamespace eez::daily {\n\
    struct ArithmeticRunRepair {\n  int left = 0, end = 0, index = -1;\n  std::int64_t\
    \ value = 0, delta = 0;\n};\ninline ArithmeticRunRepair single_repair_arithmetic_run(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = int(a.size());\n  std::vector<int> L(n, 1), R(n,\
    \ 1);\n  auto d = [&](int i) { return I(a[i + 1]) - a[i]; };\n  for (int i = 1;\
    \ i < n; ++i) {\n    L[i] = i >= 2 && d(i - 2) == d(i - 1) ? L[i - 1] + 1 : 2;\n\
    \  }\n  for (int i = n - 2; i >= 0; --i) {\n    R[i] = i + 2 < n && d(i + 1) ==\
    \ d(i) ? R[i + 1] + 1 : 2;\n  }\n  ArithmeticRunRepair best;\n  auto take = [&](int\
    \ l, int r, int i, I v, I dx) {\n    if (r - l > best.end - best.left) {\n   \
    \   best = {l, r, i, v, dx};\n    }\n  };\n  for (int i = 0; i < n; ++i) {\n \
    \   take(i, i + R[i], -1, 0, R[i] >= 2 ? d(i) : 0);\n    if (i) {\n      I dx\
    \ = i >= 2 ? d(i - 2) : 0;\n      take(i - L[i - 1], i + 1, i, I(a[i - 1]) + dx,\
    \ dx);\n    }\n    if (i + 1 < n) {\n      I dx = i + 2 < n ? d(i + 1) : 0;\n\
    \      take(i, i + 1 + R[i + 1], i, I(a[i + 1]) - dx, dx);\n    }\n    if (i &&\
    \ i + 1 < n) {\n      I df = I(a[i + 1]) - a[i - 1];\n      if (df % 2) {\n  \
    \      continue;\n      }\n      I dx = df / 2;\n      int l = i >= 2 && d(i -\
    \ 2) == dx ? i - L[i - 1] : i - 1,\n          r = i + 2 < n && d(i + 1) == dx\
    \ ? i + 1 + R[i + 1] : i + 2;\n      take(l, r, i, I(a[i - 1]) + dx, dx);\n  \
    \  }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleRepairArithmeticRun.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleRepairArithmeticRun.hpp
layout: document
title: "\u4E00\u9805\u3092\u5909\u66F4\u3057\u3066\u4F5C\u308C\u308B\u6700\u9577\u7B49\
  \u5DEE\u533A\u9593\u3092\u5FA9\u5143\u3059\u308B"
---

整数列の高々一項を任意の整数に変更して、等差となる最長の連続区間を求める。

## API

`eez::daily::single_repair_arithmetic_run(a)`

半開 left,end、公差 delta、変更位置 index と64ビット値 value。変更なしは index=−1、空入力は空区間。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleRepairArithmeticRun.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_repair_arithmetic_run({9,7,5,10,1}); assert(p.end-p.left==5 && p.value==3);
}
~~~

## 成立する理由

各位置から左右へ伸びる等差ランを計算する。変更点で両側をつなぐ場合、中点は両隣の平均に一意で、公差が一致するランしか延長できない。変更点が区間端に来る場合も別に試す。

**関連問題：** [LC3872](https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/)
