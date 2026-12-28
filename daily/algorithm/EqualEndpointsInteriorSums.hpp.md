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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointsInteriorSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointsInteriorSums.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualEndpointsInteriorSums.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEndpointsInteriorSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEndpointsInteriorSums.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <map>\n#include\
    \ <utility>\nnamespace eez::daily {\ninline std::vector<int> equal_endpoints_interior_sums(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<std::int64_t> p(n + 1);\n  std::vector<int> out(n);\n\
    \  std::map<std::pair<int, std::int64_t>, int> cnt;\n  for (int r = 0; r < n;\
    \ ++r) {\n    p[r + 1] = p[r] + a[r];\n    if (r >= 2) {\n      ++cnt[{a[r - 2],\
    \ p[r - 1]}];\n    }\n    auto it = cnt.find({a[r], p[r] - a[r]});\n    if (it\
    \ != cnt.end()) {\n      out[r] = it->second;\n    }\n  }\n  return out;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualEndpointsInteriorSums.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualEndpointsInteriorSums.hpp
layout: document
title: "\u4E21\u7AEF\u304C\u5185\u90E8\u548C\u306B\u7B49\u3057\u3044\u533A\u9593\u3092\
  \u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
---

符号つき整数列に対し、長さ3以上で両端値がともに内部の和に等しい区間を数える。

## API

`eez::daily::equal_endpoints_interior_sums(a)`

各右端で終わる該当区間数を返す。負値・0を許す。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualEndpointsInteriorSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_endpoints_interior_sums({9,3,3,3,9})[4]==1);
}
~~~

## 成立する理由

累積和を P とすると必要条件は a[l]=a[r] と P[l+1]=P[r]−a[r]。l≤r−2 のキーだけを順に頻度表に追加する。

**関連問題：** [LC3728](https://leetcode.com/problems/stable-subarrays-with-equal-boundary-and-interior-sum/)
