---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedExtremaWindowStarts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedExtremaWindowStarts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FixedExtremaWindowStarts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedExtremaWindowStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedExtremaWindowStarts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::pair<int, int>> fixed_extrema_window_starts(const std::vector<int>\
    \ &a,\n                                                                    int\
    \ lo, int hi) {\n  if (lo > hi) {\n    throw std::invalid_argument(\"reversed\
    \ bounds\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int after_bad\
    \ = 0, last_lo = -1, last_hi = -1;\n  std::vector<std::pair<int, int>> out;\n\
    \  for (int r = 0; r < int(a.size()); ++r) {\n    if (a[r] < lo || a[r] > hi)\
    \ {\n      after_bad = r + 1;\n    }\n    if (a[r] == lo) {\n      last_lo = r;\n\
    \    }\n    if (a[r] == hi) {\n      last_hi = r;\n    }\n    out.emplace_back(after_bad,\
    \ std::max(after_bad, std::min(last_lo, last_hi) + 1));\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedExtremaWindowStarts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedExtremaWindowStarts.hpp
layout: document
title: "\u6700\u5C0F\u5024\u3068\u6700\u5927\u5024\u304C\u6307\u5B9A\u5024\u306B\u4E00\
  \u81F4\u3059\u308B\u533A\u9593\u306E\u5DE6\u7AEF\u3092\u307E\u3068\u3081\u308B"
---

整数列と下限 $L$、上限 $H$ に対して、各右端で区間最小値が $L$、区間最大値が $H$ に等しい全左端を求める。

## API

`eez::daily::fixed_extrema_window_starts(a,lo,hi)`

右端を含む各位置 i に対して、合法な左端の整数範囲 [first,second) を返す。各幅を足せば全件数。 $L\le H$。両者が等しくてもよい。合法な区間がなければ幅 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力以外に $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedExtremaWindowStarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=fixed_extrema_window_starts({1,3,5,2,7,5},1,5); assert(q[3].first==0 && q[3].second==1);
}
~~~

## 成立する理由

範囲外の値が最後に出た位置より後でなければならず、最後の $L$ と最後の $H$ の両方より後にはできない。この必要十分な二つの不等式が左端の連続した範囲を与える。

**関連問題：** [LC2444](https://leetcode.com/problems/count-subarrays-with-fixed-bounds/)
