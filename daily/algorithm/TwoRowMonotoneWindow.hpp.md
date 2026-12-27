---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_43.cpp
    title: tests/sequence_transforms/range2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowMonotoneWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowMonotoneWindow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoRowMonotoneWindow.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowMonotoneWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowMonotoneWindow.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct TwoRowMonotonePlan {\n  int l, r;\n  std::vector<int> row;\n};\ninline\
    \ TwoRowMonotonePlan two_row_monotone_window(const std::vector<std::array<int,\
    \ 2>> &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n = int(a.size());\n\
    \  std::vector<std::array<int, 2>> par(n);\n  std::array<int, 2> len{};\n  int\
    \ best = 0, end = 0, side = 0;\n  for (int i = 0; i < n; ++i) {\n    std::array<int,\
    \ 2> w{1, 1};\n    for (int j = 0; j < 2; ++j) {\n      par[i][j] = -1;\n    \
    \  if (i) {\n        for (int t = 0; t < 2; ++t) {\n          if (a[i - 1][t]\
    \ <= a[i][j] && len[t] + 1 > w[j]) {\n            w[j] = len[t] + 1;\n       \
    \     par[i][j] = t;\n          }\n        }\n      }\n      if (w[j] > best)\
    \ {\n        best = w[j];\n        end = i + 1;\n        side = j;\n      }\n\
    \    }\n    len = w;\n  }\n  TwoRowMonotonePlan q{end - best, end, {}};\n  int\
    \ p = side;\n  for (int j = end - 1; j >= q.l; --j) {\n    q.row.push_back(p);\n\
    \    p = par[j][p];\n  }\n  std::reverse(q.row.begin(), q.row.end());\n  return\
    \ q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRowMonotoneWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRowMonotoneWindow.hpp
layout: document
title: "\u5404\u4F4D\u7F6E\u3067\u4E8C\u5019\u88DC\u304B\u3089\u9078\u3093\u3067\u6700\
  \u9577\u306E\u975E\u6E1B\u5C11\u533A\u9593\u3092\u5FA9\u5143\u3059\u308B"
---

各位置に二つの整数がある。連続区間を一つ取り、位置ごとに一方を選んで非減少に並べられる最長区間と選び方を求める。

## API

`eez::daily::two_row_monotone_window(rows)`

0 始まり半開区間と、その各位置で選んだ行番号を返す。 各位置は array<int,2>。空入力は空区間。等値は許され、同長なら左端が最小の区間を優先する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、復元込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoRowMonotoneWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=two_row_monotone_window({ {2,1},{3,2},{1,1} }); assert(q.r-q.l==2);
}
~~~

## 成立する理由

前位置で選んだ行が決まれば、その値以下ではなくその値以上の今回値を使える。末尾行二通りごとの連続長と親を保存し、右端で最大になった経路をたどる。

**関連問題：** [LC2771](https://leetcode.com/problems/longest-non-decreasing-subarray-from-two-arrays/)
