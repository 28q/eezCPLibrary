---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_23.cpp
    title: tests/sequence_transforms/range2_23.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CrossArraySingleSegmentSwap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossArraySingleSegmentSwap.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CrossArraySingleSegmentSwap.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrossArraySingleSegmentSwap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CrossArraySingleSegmentSwap.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct AlignedSegmentSwap {\n  std::int64_t score;\n  int row,\
    \ l, r;\n};\ninline AlignedSegmentSwap cross_array_single_segment_swap(const std::vector<int>\
    \ &a,\n                                                          const std::vector<int>\
    \ &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != b.size()) {\n    throw std::invalid_argument(\"different lengths\");\n  }\n\
    \  using I = std::int64_t;\n  std::array<I, 2> base{}, s{}, best{};\n  std::array<int,\
    \ 2> left{}, sl{}, sr{};\n  for (int i = 0; i < (int)a.size(); ++i) {\n    base[0]\
    \ += a[i];\n    base[1] += b[i];\n    I d = static_cast<I>(b[i]) - a[i];\n   \
    \ for (int j = 0; j < 2; ++j) {\n      s[j] += (j ? -d : d);\n      if (s[j] >\
    \ best[j]) {\n        best[j] = s[j];\n        sl[j] = left[j];\n        sr[j]\
    \ = i + 1;\n      }\n      if (s[j] < 0) {\n        s[j] = 0;\n        left[j]\
    \ = i + 1;\n      }\n    }\n  }\n  int win = (base[1] + best[1] > base[0] + best[0]);\n\
    \  return {base[win] + best[win], win, sl[win], sr[win]};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CrossArraySingleSegmentSwap.hpp
  requiredBy:
  - tests/sequence_transforms/range2_23.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CrossArraySingleSegmentSwap.hpp
layout: document
title: "\u4E8C\u5217\u306E\u540C\u4F4D\u7F6E\u533A\u9593\u3092\u4E00\u5EA6\u4EA4\u63DB\
  \u3057\u3066\u7247\u65B9\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

同長の整数列 $A,B$ に対し、高々一つの同位置区間を両列で交換する。得られる二列のうち大きい方の総和を最大化する。

## API

`eez::daily::cross_array_single_segment_swap(a,b)`

最大総和、どちらの列が得点を達成するか、交換する半開区間。 符号付きの値に対応。長さが異なる場合は invalid_argument。空区間は交換なし。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CrossArraySingleSegmentSwap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cross_array_single_segment_swap({60,60,60},{10,90,10}); assert(p.score==210);
}
~~~

## 成立する理由

$A$ 側の変化量は選択区間での $B_i-A_i$ の和。左右を替えた場合も同様なので、二方向の差について最大区間和を同時に追い、それぞれの元の総和に加える。

**関連問題：** [LC2321](https://leetcode.com/problems/maximum-score-of-spliced-array/)
