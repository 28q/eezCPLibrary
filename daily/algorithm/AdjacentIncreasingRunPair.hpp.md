---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentIncreasingRunPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentIncreasingRunPair.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdjacentIncreasingRunPair.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentIncreasingRunPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentIncreasingRunPair.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct AdjacentIncreasingRuns {\n  int left, length;\n};\ninline AdjacentIncreasingRuns\
    \ adjacent_increasing_run_pair(const std::vector<int> &a) {\n  if (a.size() >\
    \ static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  AdjacentIncreasingRuns out{0,\
    \ 0};\n  int n = (int)a.size(), previous = 0;\n  for (int l = 0; l < n;) {\n \
    \   int r = l + 1;\n    while (r < n && a[r - 1] < a[r]) {\n      ++r;\n    }\n\
    \    int len = r - l, k = std::min(len, previous);\n    if (k > out.length) {\n\
    \      out = {l - k, k};\n    }\n    if (len / 2 > out.length) {\n      out =\
    \ {l, len / 2};\n    }\n    previous = len;\n    l = r;\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentIncreasingRunPair.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentIncreasingRunPair.hpp
layout: document
title: "\u96A3\u63A5\u3059\u308B\u540C\u3058\u9577\u3055\u306E\u4E8C\u3064\u306E\u72ED\
  \u7FA9\u5897\u52A0\u533A\u9593\u3092\u6700\u9577\u5316\u3059\u308B"
---

整数列から、同じ長さで互いに隣接する狭義増加な二つの連続区間を選ぶ。実現できる最大の区間長と開始位置を求める。

## API

`eez::daily::adjacent_increasing_run_pair(a)`

最適長 $k$ と左区間の開始位置。二要素に満たない場合は長さ 0。 境界で一度値が下がってもよいし、一つの長い増加列を二分してもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentIncreasingRunPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_increasing_run_pair({2,3,4,1,5,7}); assert(p.length==3 && p.left==0);
}
~~~

## 成立する理由

最大増加連の中だけで取る場合は長さの半分。増加連の境界をまたぐとき、左区間と右区間の一方ずつが境界に接するため二連の短い方が限界。全増加連を左から一回だけ調べる。

**関連問題：** [LC3350](https://leetcode.com/problems/adjacent-increasing-subarrays-detection-ii/)
